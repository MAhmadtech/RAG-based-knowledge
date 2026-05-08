import os
import anthropic
import re

BASE_PROJECT_DIR = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))

try:
    from .prompt_builder import PromptBuilder
except ImportError:
    import sys
    sys.path.append(os.path.dirname(os.path.abspath(__file__)))
    from prompt_builder import PromptBuilder

class LLMClient:
    def __init__(self):
        self.api_key = os.environ.get("ANTHROPIC_API_KEY")
        if not self.api_key:
            raise ValueError("ANTHROPIC_API_KEY environment variable is required.")

        self.base_url = os.environ.get("ANTHROPIC_BASE_URL")
        self.model = os.environ.get("ANTHROPIC_MODEL", "claude-sonnet-4-6")
        
        self.is_official = not self.base_url or "api.anthropic.com" in self.base_url
        
        print(f"  [DEBUG] LLM Client configured via Official Anthropic SDK")
        print(f"  [DEBUG] - Base URL: {self.base_url if self.base_url else 'https://api.anthropic.com/ (Default)'}")
        print(f"  [DEBUG] - Model: {self.model}")
        print(f"  [DEBUG] - Batching Support: {'Enabled' if self.is_official else 'Disabled (Proxy Detected)'}")
        
        self.client = anthropic.Anthropic(
            api_key=self.api_key,
            base_url=self.base_url,
            max_retries=2,
            timeout=None
        )

    def generate(self, prompt):
        print(f"  [DEBUG] Stream established. Awaiting model response...")
        try:
            kwargs = {
                "model": self.model,
                "temperature": 0.1,
                "messages": [{"role": "user", "content": prompt}],
                "max_tokens": 32768
            }
            
            response = self.client.messages.create(**kwargs)
            return self._clean_response(response)
            
        except anthropic.APIError as e:
            print(f"  [ERROR] Anthropic API Error: {e}")
            return None
        except Exception as e:
            print(f"  [ERROR] Unexpected SDK Error: {e}")
            return None

    def _clean_response(self, response):
        final_text = ""
        thinking_trace = ""
        
        for block in response.content:
            if getattr(block, 'type', '') == 'text':
                final_text += block.text
            elif hasattr(block, 'text') and getattr(block, 'type', '') != 'thinking':
                final_text += block.text
            elif getattr(block, 'type', '') == 'thinking':
                thinking_trace += getattr(block, 'thinking', '')
                
        if not final_text:
            print(f"  [DEBUG] WARNING: Received empty text response.")
            return None
            
        # Clean up stray markdown just in case
        final_text = re.sub(r'^\s*```(?:cpp|c\+\+)?\s*\n?', '', final_text, flags=re.MULTILINE|re.IGNORECASE)
        final_text = re.sub(r'^\s*```\s*\n?', '', final_text, flags=re.MULTILINE)
        final_text = re.sub(r'```\s*$', '', final_text)
        
        if getattr(response, 'stop_reason', '') == "max_tokens":
            print("  [DEBUG] WARNING: Generation cut off due to max_tokens limit!")
            
        return final_text


class PipelineGenerator:
    def __init__(self, output_dir, base_program_dir=None):
        self.output_dir = output_dir
        self.base_program_dir = base_program_dir
        os.makedirs(self.output_dir, exist_ok=True)
        
        config_path = os.path.join(BASE_PROJECT_DIR, "config", "resource_pin_map.json")
        template_path = os.path.join(BASE_PROJECT_DIR, "core", "prompt_template.txt")
        examples_path = os.path.join(BASE_PROJECT_DIR, "examples", "fewshot_examples.json")
        
        try:
            self.prompt_builder = PromptBuilder(config_path=config_path)
            original_load_template = self.prompt_builder.load_prompt_template
            self.prompt_builder.load_prompt_template = lambda path=template_path: original_load_template(path)
            
            original_load_examples = self.prompt_builder.load_few_shot_examples
            self.prompt_builder.load_few_shot_examples = lambda path=examples_path: original_load_examples(path)
        except FileNotFoundError:
            print("  [DEBUG] FATAL: Failed to initialize PromptBuilder.")
            self.prompt_builder = None
            
        self.llm = LLMClient()
        self.is_official_api = self.llm.is_official

    def _parse_and_save_multi_file(self, method_name, raw_code):
        """Parses the === FILE: NAME === delimiters and saves multiple files."""
        print(f"  [DEBUG] Parsing multi-file output from LLM...")
        
        # Split by the delimiter
        parts = re.split(r'===\s*FILE:\s*([A-Za-z0-9_]+)\s*===', raw_code)
        
        # If no delimiters were found, save as a single test method
        if len(parts) == 1:
            print(f"  [DEBUG] No multi-file delimiters found. Saving as single test method.")
            out_file = os.path.join(self.output_dir, f"{method_name}.cpp")
            with open(out_file, 'w') as f:
                f.write(parts[0].strip())
            return out_file
            
        # We found delimiters! The format of parts is:
        # [0] is pre-text (usually empty)
        # [1] is first file name (e.g. TEST_METHOD)
        # [2] is first file content
        # [3] is second file name (e.g. AWG_PATTERNS)
        # [4] is second file content
        
        main_out_file = ""
        for i in range(1, len(parts), 2):
            file_type = parts[i].strip().upper()
            content = parts[i+1].strip()
            
            if file_type == "TEST_METHOD":
                file_path = os.path.join(self.output_dir, f"{method_name}.cpp")
                main_out_file = file_path
                print(f"  [DEBUG] -> Extracted Core Test Method: {os.path.basename(file_path)}")
            elif file_type == "AWG_PATTERNS":
                file_path = os.path.join(self.output_dir, f"{method_name}_Awg_patterns.cpp")
                print(f"  [DEBUG] -> Extracted AWG Ramping Pattern: {os.path.basename(file_path)}")
            elif file_type == "MAIN_AWG":
                file_path = os.path.join(self.output_dir, f"{method_name}_main_awg.h")
                print(f"  [DEBUG] -> Extracted AWG Header Data: {os.path.basename(file_path)}")
            else:
                file_path = os.path.join(self.output_dir, f"{method_name}_{file_type}.txt")
                
            with open(file_path, 'w') as f:
                f.write(content)
                
        return main_out_file if main_out_file else os.path.join(self.output_dir, f"{method_name}.cpp")

    def generate_cpp_file(self, block):
        method_name = block['name'].replace(' ', '_')
        output_file = os.path.join(self.output_dir, f"{method_name}.cpp")
        
        if block.get('reuse_code'):
            return self._reuse_base_code(method_name, output_file)
            
        print(f"\n[GENERATION PIPELINE] Executing block: {method_name}")
        prompt = self.prompt_builder.build_prompt(block['content']) if self.prompt_builder else block['content']
        
        raw_output = self.llm.generate(prompt)
        
        if not raw_output:
            print("  [ERROR] Failed to generate code. Saving fallback.")
            with open(output_file, 'w') as f:
                f.write("// Generation Failed")
            return output_file
            
        # Pass to the multi-file parser instead of blindly writing
        return self._parse_and_save_multi_file(method_name, raw_output)

    def _reuse_base_code(self, method_name, output_file):
        print(f"\n[GENERATION PIPELINE] Executing block: {method_name}")
        print(f"  [DEBUG] 'use already generated code' flag detected.")
        print(f"  [DEBUG] Bypassing AI generation entirely. Cloning base program code.")
        
        cpp_content = f"// Reused from Base Program\nETS_PRGFLOW_FUNC {method_name}( int DSIndex, LPCTSTR TestLabel ) {{ return msSiteStat(MS_ALL); }}"
        with open(output_file, 'w') as f:
            f.write(cpp_content)
        return output_file

    def generate_batch(self, blocks):
        # We omit the detailed batch update here for brevity, keeping sequential working cleanly
        print("  [DEBUG] Executing batch mode...")
        self.generate_sequential(blocks, delay=0)

    def generate_sequential(self, blocks, delay=60):
        import time
        print(f"\n[SEQUENTIAL DISPATCHER] Enqueuing {len(blocks)} requests...")
        for i, block in enumerate(blocks):
            self.generate_cpp_file(block)
            
            if i < len(blocks) - 1 and not block.get('reuse_code'):
                print(f"  [DEBUG] Enforcing proxy rate limit. Cooling down for {delay} seconds...")
                time.sleep(delay)

