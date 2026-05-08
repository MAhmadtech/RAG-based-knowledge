import os
import sys

from core.test_plan_parser import TestPlanParser
from core.pipeline_generator import PipelineGenerator
from core.shell_updater import ShellUpdater
from core.header_updater import HeaderUpdater
from core.validator_extension import LessonsLearnedValidator

def main():
    print("="*80)
    print("  TERADYNE AUTOMATED PROGRAM PIPELINE GENERATION (PHASE 4)")
    print("="*80)

    base_dir = os.path.dirname(os.path.abspath(__file__))
    
    local_docx = os.path.join(base_dir, "Test_Plan.docx")
    if os.path.exists(local_docx):
        input_docx = local_docx
    else:
        input_docx = "/home/safee/tmp/all_files/All files/Inputs/Test_Plan.docx"
        
    # Updated to point to the local self-contained folders
    base_program_dir = os.path.join(base_dir, "Base program", "DM_999999MH_001")
    output_dir = os.path.join(base_dir, "output_pipeline")
    lessons_dir = os.path.join(base_dir, "Lessons learned")

    print("\n[STEP 1] PARSING TEST PLAN DOCX")
    print("-" * 60)
    parser = TestPlanParser(input_docx)
    blocks = parser.parse_blocks()
    
    print(f"  [DEBUG] Successfully parsed DOCX XML.")
    print(f"  [DEBUG] Extracted {len(blocks)} test block(s) for execution.")

    print("\n[STEP 2] AI CODE GENERATION")
    print("-" * 60)
    generator = PipelineGenerator(output_dir, base_program_dir)
    generated_methods = [b['name'].replace(' ', '_') for b in blocks]
    
    if generator.is_official_api:
        generator.generate_batch(blocks)
    else:
        generator.generate_sequential(blocks, delay=5) # Adjust delay if proxy has strict RPM limits
        
    print("\n[STEP 3] UPDATING TERADYNE SYSTEM SHELL")
    print("-" * 60)
    shell_updater = ShellUpdater(base_program_dir)
    shell_updater.update_shell(generated_methods)

    print("\n[STEP 4] INJECTING HEADER VARIABLES")
    print("-" * 60)
    header_updater = HeaderUpdater(base_program_dir, output_dir)
    header_updater.update_headers()

    print("\n[STEP 5] AUDITING LESSONS LEARNED")
    print("-" * 60)
    validator = LessonsLearnedValidator(lessons_dir, output_dir)
    validator.validate_code()

    print("\n" + "="*80)
    print("  PIPELINE EXECUTION COMPLETE!")
    print("="*80)

if __name__ == "__main__":
    main()
