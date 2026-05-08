# RAG-based-knowledge
# Teradyne C++ Automated Code Generator (Phase 4)

Welcome to the automated pipeline for converting plain-English Teradyne Test Plans into compile-ready C++ code.

The system has been completely upgraded to **Phase 4**, moving away from manual copy-pasting to a fully autonomous, 5-step end-to-end pipeline that parses Word Documents, streams code from LLM APIs, and injects prototypes and execution blocks directly into the Teradyne framework.

## Documentation

All documentation has been moved to the `docs/` folder:

1. **[Usage Guide (docs/usage.md)](docs/usage.md)**: Instructions on how to set up `uv`, export your API keys, and run the pipeline (including how to override the endpoint to use synthetic proxies like Kimi).
2. **[Architecture (docs/architecture.md)](docs/architecture.md)**: A deep dive into how the 5 modular components of the Python codebase interact, how the Batch vs. Sequential API routing works, and how file extraction operates without heavy dependencies.
