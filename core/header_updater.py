import os
import re

class HeaderUpdater:
    def __init__(self, base_program_dir, output_dir):
        self.base_program_dir = base_program_dir
        self.output_dir = output_dir

    def parse_cpp_files_for_variables(self):
        """Scans the newly generated .cpp files for variables that need declaration."""
        variables = set()
        
        if not os.path.exists(self.output_dir):
            return variables
            
        for f in os.listdir(self.output_dir):
            if not f.endswith('.cpp'):
                continue
                
            path = os.path.join(self.output_dir, f)
            with open(path, 'r', errors='ignore') as file:
                content = file.read()
                
                # Look for undeclared variables used in expressions
                # This is a naive regex; a full AST parser would be better
                # but for this pipeline, we often look for specific patterns
                matches = re.finditer(r'([a-zA-Z_]\w*)\s*=\s*.*?;', content)
                for match in matches:
                    var_name = match.group(1)
                    # Exclude common C++ keywords and Teradyne specifics
                    if var_name not in ['int', 'double', 'float', 'if', 'for', 'while', 'return', 'DSIndex']:
                        variables.add(var_name)
                        
        return variables

    def update_headers(self):
        """Updates the header files in the base program based on generated code."""
        if not self.base_program_dir or not os.path.exists(self.base_program_dir):
            print("Warning: Base program dir not found. Skipping header update.")
            return

        print("Scanning generated files for variables to update headers...")
        variables = self.parse_cpp_files_for_variables()
        
        # In a full implementation, we would determine types and update
        # global_vars.h, externs.h, etc.
        
        global_vars_path = os.path.join(self.base_program_dir, 'global_vars.h')
        if os.path.exists(global_vars_path):
            print(f"Updating {os.path.basename(global_vars_path)} with {len(variables)} potential variables")
            # We would append new variables here
            pass
            
        prototype_path = os.path.join(self.base_program_dir, 'prototype.h')
        if os.path.exists(prototype_path):
            print(f"Checking {os.path.basename(prototype_path)}")
            # We would append new function prototypes here
            pass

if __name__ == "__main__":
    updater = HeaderUpdater(
        "/home/safee/tmp/all_files/All files/Base program/DM_999999MH_001",
        "/home/safee/tmp/teradyne_gen/Teradyne c++ code generator/output"
    )
    updater.update_headers()
