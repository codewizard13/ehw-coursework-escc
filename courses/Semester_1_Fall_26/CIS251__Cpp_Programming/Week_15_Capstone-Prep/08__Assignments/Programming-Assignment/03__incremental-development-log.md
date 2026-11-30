# 🛠️ Incremental Development Log

## 📘 Assignment Information

- **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
- **Assignment:** Week 15 — Capstone Preparation: Architecture, Integration, Documentation, and Demonstration
- **Author:** Eric L. Hepperle
- **Program:** Simple Election Simulator

## 📋 Initial Design and Planning

I chose an Election Simulator to demonstrate what I learned this semester in one small, explainable console program. Registered voters enter a three-word full name (no initials, no pipe character) with four tries, and the program checks it case-insensitively against `already_voted.txt`. Each valid voter picks Elvis Everton (Elf) or Denny Dwarfman (Dwarf), and one line (`Date | Time | Epoch | Full Name | Party`) is appended to that single data file. A `User` class protects the vote data. When the final registered voter votes, `declareWinner()` writes `election_results.txt` and `reportResults()` displays it. A tie goes against the last voter's party. The program uses no API keys or exotic dependencies. The cheat code and fraud log are deferred as [optional features](./12__Optional-Features-Roadmap.md).

Click here to read the [full original design approach](./05__Design-and-Planning.md)

## 🏗️ Incremental Implementation

[note to Perplexity: in markdown documents, all XML style tags should be encapsulated in backticks]

1. I first sketched a rough pseudodoce algorithm with pencil and paper. That algorithm included notes about requirements like I determined what functions, constants, decision trees, error messages, classes, etc I would need. Once I was sure my logic was mostly sound, I typed/transcribed my handwritten notes to my **[algorithm (rough draft)](./02__Algorithm-ROUGH-DRAFT.md)** file. Then I fed my algorithm to Perplexity who was able to tighten and structure / categorize / organize my algorithm into this **[algorithmic blueprint](./10__Algorithmic-Blueprint.md)** file. I instructed AI to ask me questions about anything that seemed unclear, which it did ... a whole bunch of extra questions, which I addressed.

    tHEN I used that blueprint as the basis for a new design and planning work-in-progress document. This should always represent the current state of the design and will be used to build the README file eventually, whereas (and this is important) the **[Design and Planning (original)](./05__Design-and-Planning-orig.md)** is should remain unchanged to document my original thoughts. This current file you are reading — the **[incremental development log](./03__incremental-development-log.md)** tracks the major changes between different phases and changes.


2. Created compile skeleton .cpp file stub with file comment all the includes [list what's included here or in bullets] a bunch of pre-main() todo placeholder comments, and the empty int main() return 0.

3. Added void displayWelcome(), displayClose() functions (code design decision: all functions will use pre-main prototypes and the actual function body will be after the main())

---
