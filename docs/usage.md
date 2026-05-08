# Teradyne C++ Code Generator: Usage Guide

This tool automatically parses a Teradyne Test Plan (`.docx`), extracts the test methods, generates Teradyne C++ code using Large Language Models (like Claude or Kimi), and updates the master program shell and header files.

## Prerequisites
We use **`uv`** (a blazing-fast Python package manager) for isolated and reproducible environments.

1. Ensure Python and `uv` are installed on your system.
2. Navigate to the project directory:
   ```bash
   cd "Teradyne c++ code generator"
   ```
3. Initialize the environment and install dependencies:
   ```bash
   uv venv
   uv pip install anthropic
   ```

---

## Basic Usage (Official Anthropic API)

To run the automated pipeline with the default settings (using the official Anthropic API and the `claude-sonnet-4-6` model):

1. Export your official Anthropic API Key:
   ```bash
   export ANTHROPIC_API_KEY="sk-ant-your-actual-api-key"
   ```

2. Run the pipeline:
   ```bash
   uv run main_pipeline.py
   ```
*(Note: When using the official Anthropic URL, the script will automatically use the **Asynchronous Batch API**, which processes all tests simultaneously and bypasses rate limits.)*

---

## Advanced Usage (Synthetic Proxies / Custom Models)

The pipeline is highly modular. It allows you to override the LLM endpoint and model via environment variables without touching the Python code. This is useful for utilizing proxy servers or testing alternative models like Kimi.

1. Export the proxy API Key:
   ```bash
   export ANTHROPIC_API_KEY="syn_your_proxy_key"
   ```

2. Export the Base URL of the proxy *(Do not include `/v1/messages`; the SDK appends that automatically)*:
   ```bash
   export ANTHROPIC_BASE_URL="https://api.synthetic.new/anthropic/"
   ```

3. Export the specific model string required by your proxy:
   ```bash
   export ANTHROPIC_MODEL="hf:moonshotai/kimi-k2.5"
   ```

4. Run the pipeline:
   ```bash
   uv run main_pipeline.py
   ```
*(Note: Because a proxy URL is detected, the script will automatically fall back to **Sequential Mode**. It will generate tests one-by-one and automatically pause between generations to prevent `429 Too Many Requests` rate limit errors common on proxy servers.)*

---

## Test Execution

By default, to save tokens and time during testing, `main_pipeline.py` is configured to dynamically categorize all tests found in the `.docx` file into "AWG Tests" and "Standard Tests", and randomly select **one test from each category** to execute.

To run the entire test suite (all ~55 tests), open `main_pipeline.py` and comment out or remove the random selection block under `STEP 1`.

---

## Inputs & Outputs

**Inputs:**
- The pipeline looks for a file named `Test_Plan.docx` in the root directory of the project.

**Outputs:**
When the pipeline finishes, it will:
1. Save the newly generated C++ files in the `output_pipeline/` directory. 
   * *If the AI triggered the AWG skill, it will autonomously split the output into 3 separate files: the `.cpp` test method, the `_Awg_patterns.cpp` file, and the `_main_awg.h` file!*
2. Update the `.pds` file in the Base Program directory with new execution blocks.
3. Update `global_vars.h` and `prototype.h` with the newly assigned variables and function signatures.
