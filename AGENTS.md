# Development Instructions

## Project Overview

This project is a C++20 virtual Ethernet switch. It currently models Ethernet frames, learns source MAC addresses, and returns a forwarding decision: `DROP`, `FLOOD`, or `FORWARD`.

Keep the design understandable and proportional to the project’s current scope. Avoid adding production networking features or abstractions unless the task calls for them.

## C++ Practices

- Use the C++ standard configured by the project: C++20.
- Prefer clear, direct code over clever or overly generic abstractions.
- Use standard library types that express intent and ownership clearly.
- Avoid raw owning pointers. Prefer values, references, and standard smart pointers where dynamic ownership is needed.
- Make interfaces explicit about what data they accept and what results they can return.
- Keep declarations in `include/` and implementations in `src/`, following the existing layout.
- Use descriptive names consistent with the existing domain vocabulary: frame, MAC address, port, FDB, and forwarding decision.
- Avoid unrelated formatting or style changes when making a focused change.
- Do not add dependencies unless they are needed for the requested feature and their tradeoffs are explained.

## Project Architecture

- `include/frame.h` and `src/frame.cpp` define Ethernet frame and MAC address behavior.
- `include/switch.h` and `src/switch.cpp` define switch state and forwarding logic.
- `src/main.cpp` is the small executable demonstration.
- `tests/switch_tests.cpp` contains GoogleTest coverage for switch behavior.
- `CMakeLists.txt` defines the application and test targets.

Keep responsibilities in their existing areas unless a change clearly requires a different structure. Avoid putting forwarding policy in the demo or test code.

## Plan Before Implementation

- Before making code changes, inspect the relevant source, headers, tests, and build configuration.
- Verify assumptions against the actual code and project configuration. Do not invent missing requirements or present assumptions as facts.
- For nontrivial work, first explain the intended approach in a short plan. Identify the behavior that will change, the files likely to be affected, and any assumptions or design choices.
- Wait for the user’s explicit approval of the proposed plan before implementing it.
- When the user asks to understand or review a proposal, explain it without implementing it.
- Do not modify files when the user explicitly asks for inspection, explanation, review, or a proposal only.
- If important requirements are unclear, make reasonable progress on independent analysis and ask a focused question before implementing the part that depends on the answer.
- Keep changes focused on the requested behavior.

## Testing and Verification

- Use the existing GoogleTest and CMake setup when tests are requested or needed to verify an implementation.
- Add or update tests that describe the changed behavior, including relevant edge cases.
- Prefer targeted tests first, then run the broader test suite when practical.
- Report which commands were run and whether they passed. If a command could not be run, explain why.
- Do not claim behavior is tested unless the corresponding verification was performed.
- Do not add or run tests when the user asks only for explanation or review.

## Git Safety

- Never commit or push changes unless the user explicitly requests it.
- Never change branches unless the user explicitly requests it.
- Never discard, reset, overwrite, or otherwise remove existing changes unless the user explicitly requests it.
- Before editing, inspect the working tree and preserve existing user changes.

## Explain Changes for a Learning Developer

- Explain technical ideas in plain language, defining project-specific terms such as FDB when first used.
- When describing a code change, cover what changed, why it works, and how a relevant execution path behaves.
- Use concrete examples for forwarding behavior, state changes, and edge cases.
- Distinguish confirmed bugs from design limitations and choices that depend on requirements.
- Call out assumptions and meaningful tradeoffs without overwhelming the explanation with unrelated details.

