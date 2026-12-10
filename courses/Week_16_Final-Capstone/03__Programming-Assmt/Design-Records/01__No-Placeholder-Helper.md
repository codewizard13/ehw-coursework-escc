# 🗂️ Design Record D01: Avoiding a Placeholder-Substitution Helper

## 🧭 Decision Context
**Decision ID:** D01

**Scope:** Centralized system messages and output containing runtime values.

## 🧩 Problem or Ambiguity
Some output combines fixed wording with runtime values, including the winner party and tally, `MalformedFileException` details, and admin file headings. The rule says messages come from the centralized `SystemMessage` dictionary. It was unclear whether dynamic output needed a helper using placeholder substitution or prefix/suffix composition so that `main()` and business functions contained no literal strings.

## ⚖️ Options Considered

### Option A — Templates and substitution
Store templates such as `"{party}"` and `"{count}"` in `SystemMessage`, then use a helper to substitute values. A variation stores prefix and suffix fragments for composition in code.

### Option B — Full messages with direct value output
Store complete sentences and labels in `SystemMessage`. Print dynamic values directly with `std::cout`, allowing small literal separators and units such as `": "`, `" - "`, `" votes"`, `"|"`, and `"\n"` in code.

## ✅ My Decision and Reason
**Choose Option B.** Placeholder substitution and message composition introduce string handling beyond the concepts covered and add a helper plus more edge cases to an already complex project. Small literals are inexpensive in this local console program. User-facing wording remains centralized, preserving the single-source-of-truth goal for full sentences, prompts, errors, and headings.

The rule is: complete user-facing messages belong in `SystemMessage`; only separators, units, punctuation, and line breaks may be literal output fragments in code.

## 📚 Course Concepts
- **Weeks 5–7 — Functions, strings, and references:** keep functions focused and avoid unnecessary string-manipulation helpers.
- **Week 8 — Classes and encapsulation:** `SystemMessage` stores the code, audience, and message.
- **Weeks 9–11 — OOP choices and errors:** use exceptions only where justified.
- **Weeks 14–15 — AI and integration:** reject unnecessary AI-suggested complexity.

## ⚠️ Risks and Trade-offs
- A few literals remain in `main()` and business functions, so the broader goal of having no literals anywhere is not met.
- Changing a unit such as `" votes"` requires editing code rather than only the message table.
- Dynamic output is assembled from pieces, so the message wording and values must stay in the correct order.
- **Mitigation:** during the AI ambiguities review, ask for a list of literals and reject full sentences outside the message table.

## 🔍 Verification Plan
**Decision check (no test ID assigned):** close the election with four valid votes and inspect the winner output.

- **Predicted output:** a `SystemMessage` label plus the winner and tally values with short literals, for example `Winner: Elves - 3 votes`.
- Search `main()` and business functions for string literals. Only separators, units, and newlines should remain; full sentences and user-facing wording should be in `buildSystemMessages()`.
- Confirm that `MalformedFileException` and admin heading output follow the same rule.

This is the recorded verification plan; no observed result is claimed here.

## 🔧 Implementation Impact
Keep static prompts, errors, status messages, and headings in `SystemMessage`. Build dynamic output from the corresponding message plus runtime values and only the permitted short literals. Relevant units include `SystemMessage.cpp`, `Main.cpp`, and `ElectionUtils.cpp`.

## 📎 Source Trace
- `../Capstone-Guide-Artifacts/p09__Artifacts/03__AI-Compile-Milestone/SystemMessage.cpp` — centralized prompt, status, winner, and diagnostic messages.
- `../Capstone-Guide-Artifacts/p09__Artifacts/03__AI-Compile-Milestone/Main.cpp` — retrieves centralized messages and adds the selected party to the recorded-vote message.
- `../Capstone-Guide-Artifacts/p09__Artifacts/03__AI-Compile-Milestone/ElectionUtils.cpp` — composes tally, winner, exception-detail, and admin file output.
