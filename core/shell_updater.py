import os
import re

class ShellUpdater:
    def __init__(self, base_program_dir):
        self.base_program_dir = base_program_dir

    def update_shell(self, generated_methods):
        """
        Updates the program shell according to shell_update.txt rules.
        """
        if not self.base_program_dir or not os.path.exists(self.base_program_dir):
            print(f"Warning: Base program dir {self.base_program_dir} not found. Skipping shell update.")
            return False

        print(f"Updating shell for {len(generated_methods)} new methods...")
        
        # 1. Update main project .cpp file with prototypes
        self._update_main_cpp(generated_methods)
        
        # 2. Update .pds file
        self._update_pds(generated_methods)
        
        return True

    def _get_main_cpp_path(self):
        # Look for the main .h or .cpp file that contains the prototype marker
        for f in os.listdir(self.base_program_dir):
            if f.endswith('.cpp') or f.endswith('.h'):
                path = os.path.join(self.base_program_dir, f)
                with open(path, 'r', errors='ignore') as file:
                    if 'AFX_ETS_FUNCTION_PROTOTYPES' in file.read():
                        return path
        return None

    def _update_main_cpp(self, methods):
        main_cpp = self._get_main_cpp_path()
        if not main_cpp:
            print("Could not find main .cpp file to update prototypes.")
            return

        print(f"Updating prototypes in {os.path.basename(main_cpp)}")
        with open(main_cpp, 'r', errors='ignore') as f:
            content = f.read()

        # Find the prototype section
        prototype_marker = "//{{AFX_ETS_FUNCTION_PROTOTYPES"
        if prototype_marker in content:
            new_prototypes = ""
            for method in methods:
                prototype = f"ETS_PRGFLOW_FUNC {method}( int DSIndex, LPCTSTR TestLabel );\n"
                if prototype not in content:
                    new_prototypes += prototype
            
            if new_prototypes:
                content = content.replace(prototype_marker, prototype_marker + "\n" + new_prototypes)
                with open(main_cpp, 'w') as f:
                    f.write(content)

    def _update_pds(self, methods):
        # Find .pds file
        pds_files = [f for f in os.listdir(self.base_program_dir) if f.endswith('.pds')]
        if not pds_files:
            print("Could not find .pds file.")
            return
            
        pds_path = os.path.join(self.base_program_dir, pds_files[0])
        print(f"Updating {os.path.basename(pds_path)}")
        
        with open(pds_path, 'r', errors='ignore') as f:
            content = f.read()

        new_blocks = ""
        test_order_additions = ""
        
        for method in methods:
            if f"[{method}]" not in content:
                # Add test block
                new_blocks += f"""
[{method}]
Function={method}
"","","","","","","",,,,,,,,,,,,,,,,,,"","","",""
"","","","","","","",,,,,,,,,,,,,,,,,,"","","",""
"","","","","","","",,,,,,,,,,,,,,,,,,"","","",""
"","","","","","","",,,,,,,,,,,,,,,,,,"","","",""
"","","","","","","",,,,,,,,,,,,,,,,,,"","","",""
"","","","","","","",,,,,,,,,,,,,,,,,,"","","",""
"","","","","","","",,,,,,,,,,,,,,,,,,"","","",""
"","","","","","","",,,,,,,,,,,,,,,,,,"","","",""
"","","","","","","",,,,,,,,,,,,,,,,,,"","","",""
"","","","","","","",,,,,,,,,,,,,,,,,,"","","",""
"""
                test_order_additions += f"{method}=1,\"\"\n"

        if new_blocks:
            content += new_blocks
            
            # Update Test Order
            if "[Test Order]" in content:
                content = content.replace("[Test Order]", "[Test Order]\n" + test_order_additions)
                
            with open(pds_path, 'w') as f:
                f.write(content)

if __name__ == "__main__":
    updater = ShellUpdater("/home/safee/tmp/all_files/All files/Base program/DM_999999MH_001")
    updater.update_shell(["new_test_1", "new_test_2"])
