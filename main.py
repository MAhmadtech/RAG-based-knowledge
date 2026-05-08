#!/usr/bin/env python3
"""
Teradyne Test Method Generator
Main entry point for converting test specifications to C++ code
"""

import os
import sys
import json
import argparse
from pathlib import Path

# Add core modules to path
sys.path.append(os.path.join(os.path.dirname(__file__), 'core'))

from prompt_builder import PromptBuilder
from validator import CodeValidator

class TeradyneCodeGenerator:
    def __init__(self):
        """Initialize the code generator."""
        self.prompt_builder = PromptBuilder()
        self.validator = CodeValidator()
        
        # Create output directory
        Path("output").mkdir(exist_ok=True)
        
    def load_test_specification(self, spec_path: str) -> str:
        """Load test specification from file."""
        with open(spec_path, 'r') as f:
            return f.read()
    
    def generate_code(self, test_specification: str) -> str:
        """Generate C++ code from test specification."""
        # Build prompt
        prompt = self.prompt_builder.build_prompt(test_specification)
        
        # Save prompt for debugging
        self.prompt_builder.save_prompt(prompt)
        
        # TODO: Replace with actual AI API call
        # For now, return a placeholder
        generated_code = """
// Generated C++ Test Method
#include "teradyne_headers.h"

class GeneratedTest {
public:
    void setup() {
        sp100set("VDD", 5.0);
        dpinforce("ENA", HIGH);
        dpinviset("DISB", HIGH);
    }
    
    void stimulus() {
        tmMap.system_ctrl.b.cpu_en = 1;
        serial.write("tmMap.system_ctrl.b.cpu_en", 1);
        serial.run();
        lwait(1000);
    }
    
    void measurement() {
        sp100mi("VBB", "VBB_current");
        groupgetresults();
    }
    
    void evaluation() {
        if (results.VBB_current < 10.0) {
            test_result = PASS;
        } else {
            test_result = FAIL;
        }
    }
    
    void cleanup() {
        gprclosek();
        cbitclose();
    }
};
"""
        
        return generated_code
    
    def generate_with_claude(self, test_specification: str, spec_name: str) -> str:
        """Generate C++ code using Claude file-based workflow."""
        # Build prompt
        prompt = self.prompt_builder.build_prompt(test_specification)
        
        # Save prompt for Claude
        prompt_file = self.prompt_builder.save_claude_prompt(prompt, spec_name)
        
        print(f"Prompt saved for Claude: {prompt_file}")
        print("Please process this file in Claude Code and save output to:")
        print(f"claude_outputs/{spec_name}_claude_output.txt")
        
        # Wait for Claude output
        claude_output = self.prompt_builder.load_claude_output(spec_name)
        
        if claude_output:
            return claude_output
        else:
            print("Claude output not found. Please run Claude and save the output.")
            return None
    
    def validate_and_save(self, code: str, output_path: str) -> bool:
        """Validate generated code and save if valid."""
        # Run validation
        validation_result = self.validator.full_validation(code)
        
        # Save validation report (commented out - only .cpp output needed)
        # report_path = output_path.replace('.cpp', '_validation.json')
        # with open(report_path, 'w') as f:
        #     json.dump(validation_result, f, indent=2)
        
        # Check if code is valid
        if self.validator.is_code_valid(validation_result):
            # Save the generated code
            with open(output_path, 'w') as f:
                f.write(code)
            print(f"✓ Generated valid code: {output_path}")
            return True
        else:
            # Save invalid code for review
            invalid_path = output_path.replace('.cpp', '_invalid.cpp')
            with open(invalid_path, 'w') as f:
                f.write(code)
            print(f"✗ Generated invalid code: {invalid_path}")
            # print(f"  Validation report: {report_path}")  # Commented out
            return False
    
    def process_specification(self, spec_path: str, output_name: str = None, use_claude: bool = False) -> bool:
        """Process a test specification file."""
        print(f"Processing specification: {spec_path}")
        
        # Load specification
        try:
            test_spec = self.load_test_specification(spec_path)
        except Exception as e:
            print(f"Error loading specification: {e}")
            return False
        
        # Generate code
        if use_claude:
            print("Generating C++ code with Claude...")
            spec_name = Path(spec_path).stem
            generated_code = self.generate_with_claude(test_spec, spec_name)
            
            if not generated_code:
                print("Claude workflow incomplete. Please run Claude and save output first.")
                return False
        else:
            print("Generating C++ code...")
            generated_code = self.generate_code(test_spec)
        
        # Determine output filename
        if output_name is None:
            spec_name = Path(spec_path).stem
            output_name = f"{spec_name}_generated.cpp"
        
        output_path = f"output/{output_name}"
        
        # Validate and save
        return self.validate_and_save(generated_code, output_path)

def main():
    parser = argparse.ArgumentParser(description='Generate Teradyne C++ test methods from specifications')
    parser.add_argument('spec_file', help='Path to test specification file')
    parser.add_argument('-o', '--output', help='Output filename (optional)')
    parser.add_argument('-v', '--verbose', action='store_true', help='Verbose output')
    parser.add_argument('-c', '--claude', action='store_true', help='Use Claude Code workflow')
    
    args = parser.parse_args()
    
    # Initialize generator
    generator = TeradyneCodeGenerator()
    
    # Process specification
    success = generator.process_specification(args.spec_file, args.output, args.claude)
    
    if success:
        print("Ø Code generation completed successfully!")
        return 0
    else:
        print("Ý Code generation failed. Check validation reports.")
        return 1

if __name__ == "__main__":
    sys.exit(main())
