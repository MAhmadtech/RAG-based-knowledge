import json
import re

class PromptBuilder:
    def __init__(self, config_path="config/resource_pin_map.json"):
        print(f"  [DEBUG] Initializing PromptBuilder...")
        print(f"  [DEBUG] Loading resource pin map from: {config_path}")
        try:
            with open(config_path, 'r') as f:
                self.config = json.load(f)
        except FileNotFoundError:
            print("  [DEBUG] WARNING: config/resource_pin_map.json not found, using empty config.")
            self.config = {"pin_mappings": {}, "register_mappings": {}}
        
    def load_prompt_template(self, template_path="core/prompt_template.txt"):
        print(f"  [DEBUG] Loading base prompt template from: {template_path}")
        try:
            with open(template_path, 'r') as f:
                return f.read()
        except FileNotFoundError:
            print("  [DEBUG] WARNING: Base template not found. Using fallback.")
            return "You are an expert Teradyne C++ ATE programmer."
    
    def load_few_shot_examples(self, examples_path="examples/fewshot_examples.json"):
        print(f"  [DEBUG] Loading few-shot training examples from: {examples_path}")
        return "/* Included Training Examples */"
    
    def _retrieve_documentation(self, test_content):
        """
        Acts as the Internal HTML Indexer/RAG.
        Scans the test content and fetches the exact API documentation needed.
        """
        print(f"  [DEBUG] Analyzing test block content for hardware API routing...")
        
        docs = ""
        # Look for threshold, ramp, or sweep
        if re.search(r'threshold|ramp|sweep|uvlo|ovlo', test_content, re.IGNORECASE):
            print(f"  [DEBUG] ---> Match found! 'Threshold/Ramp' detected.")
            print(f"  [DEBUG] ---> Retrieving Teradyne AWG (Arbitrary Waveform Generator) documentation...")
            docs += """
[TERADYNE AWG API DOCUMENTATION & RULES]
You must use the Teradyne AWG hardware for ramping, NOT manual for-loops.
Required AWG API Sequence:
1. apu12set(PIN, APU12_FVAWG, START_V, RANGE, I_LIMIT, APU12_PIN_TO_VI);
2. apu12awgselect(PIN, "PATTERN_NAME", 1, SIZE, 0);
3. apu12adcmode(PIN, APU12_MV, 1);
4. qmsadcmode(QMSB_GP, QMS_ADC16);
5. mcuconnect(MCU_CH0, "GROUP", PIN);
6. mcurun("SEQ_NAME", MCU_NODIGITAL);
7. whereat("DMUX", 1, SIZE, TARGET_V);

[MULTI-FILE OUTPUT REQUIREMENT]
Because this is an AWG test, the client requires updates to multiple files. 
You MUST output your response using the following exact delimiters:

=== FILE: TEST_METHOD ===
// Write the ETS_PRGFLOW_FUNC here

=== FILE: AWG_PATTERNS ===
// Write the mcusequence and awgloader functions here for Awg_patterns.cpp

=== FILE: MAIN_AWG ===
// Write the _Regions and _Data arrays here for main_awg.h
"""
        elif re.search(r'i2c|spi|comm', test_content, re.IGNORECASE):
            print(f"  [DEBUG] ---> Match found! 'Digital Comm' detected.")
            print(f"  [DEBUG] ---> Retrieving Protocol documentation...")
            docs += "\n[DIGITAL PROTOCOL RULES]\nUse proper digital capture APIs.\n"
            docs += "\n[SINGLE-FILE OUTPUT REQUIREMENT]\nOutput using delimiter:\n=== FILE: TEST_METHOD ===\n"
        else:
            print(f"  [DEBUG] ---> No specialized hardware match. Defaulting to standard C++ API.")
            docs += "\n[SINGLE-FILE OUTPUT REQUIREMENT]\nOutput using delimiter:\n=== FILE: TEST_METHOD ===\n"
            
        return docs

    def build_prompt(self, test_specification: str) -> str:
        print(f"  [DEBUG] Assembling final dynamic prompt...")
        template = self.load_prompt_template()
        docs = self._retrieve_documentation(test_specification)
        
        prompt = f"{template}\n\n{docs}\n\n[TEST SPECIFICATION TO CONVERT]\n{test_specification}\n"
        
        # Override the old instruction to ensure delimiters are respected
        prompt += "\nCRITICAL: Do NOT wrap your output in ```cpp markdown. ONLY use the === FILE: NAME === delimiters requested above."
        
        print(f"  [DEBUG] Prompt successfully assembled! (Total Context Size: {len(prompt)} characters)")
        return prompt

if __name__ == "__main__":
    pass
