# Teradyne C++ Automated Pipeline Architecture

This document details the internal architecture of the Teradyne C++ Code Generator (Phase 4), detailing the modular pipeline execution, intelligent document routing, and file parsing strategies.

## System Overview
The pipeline is designed to be a fully autonomous workflow. It bridges the gap between hardware test engineers (who write plain-English test plans) and the Teradyne ATE framework (which strictly requires structured C++ files, updated shell components, linked header variables, and multi-file AWG patterns).

The pipeline strictly isolates components to ensure modularity. If Teradyne's header formats change, only the `header_updater.py` needs tweaking. If the DOCX format changes, only `test_plan_parser.py` is updated.

## Directory Structure
```text
Teradyne C++ Code Generator/
├── config/
│   └── resource_pin_map.json       # Dictionary mapping English pin names to hardware APU resources
├── core/
│   ├── header_updater.py           # Regex-based variable extraction and header injection
│   ├── pipeline_generator.py       # LLM Orchestrator (Batch, Sequential, Multi-File output parser)
│   ├── prompt_builder.py           # Intelligent Document Router & Prompt Compiler
│   ├── prompt_template.txt         # The rigid rules the LLM must follow to write Teradyne C++
│   ├── shell_updater.py            # Modifies the master Teradyne .pds flow and .h prototypes
│   ├── test_plan_parser.py         # Extracts test blocks from DOCX XML natively
│   └── validator_extension.py      # Audits generated code against historical "Lessons Learned"
├── docs/                           # Documentation (Usage, Architecture)
├── examples/
│   └── fewshot_examples.json       # Perfect code examples injected into the prompt to train the AI
├── output_pipeline/                # Destination for the generated .cpp files
├── main_pipeline.py                # The primary execution script
└── Test_Plan.docx                  # The user-provided Test Plan (Input)
```

---

## Module Breakdown

### 1. `test_plan_parser.py` (The Extractor)
Instead of relying on heavy dependencies like `python-docx`, this module natively extracts text from the DOCX's inner `word/document.xml` using `xml.etree.ElementTree`. 
- **Block Identification**: It uses Regex to find headings and split the text into discrete test blocks (e.g. `VL1_Thresholds_Measurement`).
- **Smart Filtering**: It filters out "Table of Contents" entries and normalizes whitespace.
- **Code Reuse Detection**: It scans for the phrase *"use already generated code"*. If found, it flags the block so the pipeline skips AI generation and creates a cloned template of the base program instead.

### 2. `prompt_builder.py` (The Intelligent Router)
This module acts as a smart RAG (Retrieval-Augmented Generation) indexer. 
- Instead of feeding the AI generic instructions, it scans the incoming test block for hardware-specific keywords (e.g., `threshold`, `ramp`, `uvlo`). 
- If a match is found, it injects the exact, proprietary Teradyne AWG hardware API documentation directly into the system prompt. It also explicitly commands the AI to use `=== FILE: NAME ===` delimiters so the output can be parsed into multiple files.

### 3. `pipeline_generator.py` (The AI Engine)
This is the core engine connecting the tool to Anthropic (or compatible synthetic proxies). It executes via the official `anthropic` Python SDK.

- **Dual-Mode Dispatcher**:
  - **Batch Mode**: If connected to the official `api.anthropic.com`, it packages all tests into a JSONL array and submits a single request to the Anthropic Message Batch API. This bypasses rate limits entirely and reduces API costs by 50%.
  - **Sequential Mode**: If connected to a synthetic proxy (e.g., `api.synthetic.new`), it requests files one-by-one. After each file is saved, it executes an artificial timeout delay to cool down and respect the strict `429 Too Many Requests` limit common on proxy servers.
- **Multi-File Parser**: Large reasoning models return text mixed with markdown. The engine explicitly filters out "Thinking Blocks" (`<think>`) and uses regex to strip all markdown tags. Furthermore, if the AI output contains `=== FILE: ===` delimiters (triggered by the AWG skill), the engine automatically splits the response and saves the `Awg_patterns.cpp`, `main_awg.h`, and core test `.cpp` files separately to disk.

### 4. `shell_updater.py` (The Integrator)
Once the C++ files are generated, the overarching Teradyne framework must be made aware of them.
- **Header Prototypes**: Scans the Base Program directory for `.h` and `.cpp` files containing the `//{{AFX_ETS_FUNCTION_PROTOTYPES` marker. It injects a prototype for every new test generated.
- **Program Data Sheet (.pds)**: Modifies the `.pds` file to insert a 10-line property block for each new test and appends them to the `[Test Order]` execution list, setting them to active (`=1`).

### 5. `header_updater.py` (The Linker)
The LLM will inevitably create new variables (like `DOUBLE_MEASUREMENT meas_out1[NUM_SITES]`) to store test results.
- **Extraction**: Reads the generated `.cpp` outputs and uses regex to pull all variable names being assigned values.
- **Filtering**: Ignores common C++ control structures (`for`, `int`, `if`).
- **Injection**: Pushes these undeclared variables into `global_vars.h` so the code links properly during compilation.

### 6. `validator_extension.py` (The Auditor)
A future-proofing module designed to ingest `.txt` files from a `/Lessons learned/` directory. It cross-references the newly generated code against historical bugs or team standards, ensuring regressions don't occur.

---

## Architecture Flow (Execution)

When `uv run main_pipeline.py` is invoked:
1. Load Environment Variables (API Key, Base URL, Model).
2. Instantiate `TestPlanParser`, returning an array of Test Block objects.
3. Categorize tests and select execution targets.
4. Instantiate `PipelineGenerator`. Generate C++ strings for each block, sanitize them, split into multiple files if AWG is triggered, and save to `/output_pipeline`.
5. Pass the list of generated function names to `ShellUpdater` to bind them to the `.pds` framework.
6. Pass the output directory to `HeaderUpdater` to extract missing variables and update `global_vars.h`.
7. Run `LessonsLearnedValidator` to provide a final safety audit. 
