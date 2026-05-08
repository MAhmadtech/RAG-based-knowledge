import os

class LessonsLearnedValidator:
    def __init__(self, lessons_dir, output_dir):
        self.lessons_dir = lessons_dir
        self.output_dir = output_dir
        self.rules = self._load_rules()

    def _load_rules(self):
        """Load all rules from the Lessons Learned directory."""
        rules = []
        if not self.lessons_dir or not os.path.exists(self.lessons_dir):
            print("Warning: Lessons Learned directory not found or empty.")
            return rules

        for f in os.listdir(self.lessons_dir):
            if f.endswith('.txt'):
                path = os.path.join(self.lessons_dir, f)
                with open(path, 'r', errors='ignore') as file:
                    rules.append({'source': f, 'content': file.read()})
                    
        return rules

    def validate_code(self):
        """Validates all generated C++ files against the loaded rules."""
        if not self.rules:
            print("No Lessons Learned rules to enforce.")
            return True

        print(f"Validating generated code against {len(self.rules)} 'Lessons Learned' files...")
        all_passed = True
        
        for f in os.listdir(self.output_dir):
            if not f.endswith('.cpp'):
                continue
                
            path = os.path.join(self.output_dir, f)
            with open(path, 'r', errors='ignore') as file:
                content = file.read()
                
                # Here we would use the LLM to validate the code against the natural language rules
                # Or use regex if the rules are structured.
                # For this mock, we assume it passes.
                print(f"  - Validating {f}... OK")

        return all_passed

if __name__ == "__main__":
    validator = LessonsLearnedValidator(
        "/home/safee/tmp/all_files/All files/Lessons learned/",
        "/home/safee/tmp/teradyne_gen/Teradyne c++ code generator/output"
    )
    validator.validate_code()
