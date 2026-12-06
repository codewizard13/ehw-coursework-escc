# 🛠️ Incremental Development Log

> --- --- ---
> - **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
> - **Assignment:** Week 16 — Capstone: The Object-Oriented Logic & Architecture Challenge
> - **Author:** Eric L. Hepperle
> - **Program:** FINAL-CAPSTONE: Simple Election Simulator
> --- --- ---


## 📋 Initial Design and Planning

This project continues from the compile skeleton I created in Week 15. Before writing anything new, I reviewed all of the instructor feedback and noted the areas where I could improve. Here is a concise list of what was stated.

### 🗒️ Week 13 Feedback

- The common `ttl` abbreviation for variable names reduces clarity. For this capstone assignment, I need to use explicit, descriptive names instead.
- I lost a point for warnings about signed/unsigned comparisons.

To make sure warnings get caught from now on, I updated the CodeRunner extension in my VS Code `settings.json` to compile with the `g++ -std=c++17 -Wall -Wextra -pedantic` options, like this:

```sh
"cpp": "cls && cd $dir && g++ -std=c++17 -Wall -Wextra -pedantic $fileName -o $fileNameWithoutExt && $dir$fileNameWithoutExt",
```

### 🗒️ Week 15 Feedback

- **Design gap:** The plan should specify how `declareWinner()` receives the loaded votes and includes the newly recorded fourth vote. I don't fully understand what that means yet, so I'll ask Perplexity for clarity.

> - [ ] ❓ //TODO: Ask Perplexity for clarity!

- **Unused parameters:** My placeholder functions had 7 unused parameters, which produced warnings. I didn't realize that would be an issue, but the instructor did say the code should compile without warnings.
- **Defunct test IDs:** The class plan refers to TEST IDs from an earlier draft that no longer exist.
- **Misleading placeholder:** The save placeholder prints "Vote recorded!" even though it writes to no file.

### ❓ My Own Questions

- Should I use `clear()` or `reset()` anywhere in here?
- Should I use class destructors? Why or why not?

> - [ ] ❓ //TODO: Should I standardize and finalize my pseudocode/logic blueprint files into a single final blueprint?

## 🧭 Moving Forward

The next step is to start with the compile skeleton and make everything work incrementally, piece by piece. The one challenge I will have is to be mindful of errors I encounter that could fulfill the Logic Problem Solving Capstone Guide and final project checklist requirements.

### 📌 Project Requirements

From my reading, the requirements are basically:

- [ ] 1. Use structured control flow (e.g., `if/else`, `switch`, loops).
- [ ] 2. Include robust input validation so **user errors** don't crash my app.
- [ ] 3. Write custom functions using pass-by-reference and clean data structures (e.g., `vector`, `map`, or custom structs).
- [ ] 4. Solve a non-trivial problem with sound algorithmic logic and structured data flow.
- [ ] 5. Use C++ Essentials 2 concepts effectively (encapsulation, inheritance, polymorphism), chosen deliberately for logical reasons. At least 2 are required, but this is confusing because the AI Studio Capstone Guide says inheritance and polymorphism (and thus virtual functions) are optional. The concepts are:
   - **Classes & objects:** clean encapsulation of data and member functions.
   - **Inheritance:** a logical base class with specialized derived classes.
   - **Polymorphism & virtual functions:** dynamic behavior overridden across derived classes to solve a specific architectural problem.
- [ ] 6. Build well-thought-out class hierarchies (where applicable).
- [ ] 7. Have no logical flaws, edge-case crashes, or architecture I can't explain.
- [ ] 8. Demonstrate the ability to catch AI logic errors, handle edge cases, and refine code through active reasoning rather than blind copy-pasting.
- [ ] 9. Compile without warnings, per instructor feedback.

> **Decision:** In my program, I am not using inheritance or polymorphism because it is not needed.

### 👀 Things I Need to Look Out For

- Summarizing and describing my app's architectural logic, class hierarchies, and design trade-offs.
- Finding a specific moment where Kiro or AI Studio's first draft introduced a logical bug, edge-case failure, or inefficient design.
- Explaining how I used my own reasoning to fix the prompt or correct the logic.
- Answering these reflection questions:
  - What complex rules, data flows, or game mechanics did I model?
  - How did I break a large problem down into manageable classes, functions, and loops?
  - How did I guide the AI assistant?
  - What logical errors did I catch and fix myself?
  - What did I learn about software problem solving?

### ✅ Final App Assignment Checklist

> **CLARIFICATION:** The checklist below relates to the deliverables for the final C++ program. However, there are additional deliverables (e.g., the NotebookLM explainer video, the other video explanation, and a written 1-page synopsis) that are not addressed in this document, per se.

These notes are from the project checklist:

- [ ] Project compiles and runs from clean source.
- [ ] All required C++ features are present for a reason, not merely added to satisfy a checklist.
- [ ] Input validation and failure paths have been tested.
- [ ] File data can be created/read/updated as required.
- [ ] At least **10 documented test cases** include expected and observed outcomes.
- [ ] No API keys, passwords, tokens, or private data are submitted.
- [ ] AI Studio prompts and verification notes are included.
- [ ] I can explain each major function/class and demonstrate how the program meets requirements.
- [ ] README and demonstration evidence are included.


## 🏗️ Incremental Implementation

### 1. Align Pseudocode to Skeleton

My time was severely limited on the Week 15 assignment, so I used AI to help evaluate alternative strategies and worked within the time crunch. Because I designed the original program logic myself, it was easy to spot AI suggestion errors quickly. However, the longer the document an AI produces, the more time it takes to review for issues and inconsistencies. I missed a few things because I hadn't wrangled the assistants into limiting their response length. In my experience, 300-500 words works best.

A challenge I foresee right off the bat is aligning my pseudocode blueprint with the compile skeleton. I want the blueprint to be well-structured and to match the skeleton, and that will take some time before I can start coding in earnest.

---

12/06/26, 5:00 am

> #NOTE: Since I'm on a time crunch to finish this final project, to keep me on track, I"m tracking how long it takes me to do what, therefore, I'll be including timestamps in this log periodically.


---

5:07 am 

- Done migrating blueprint files into own folder for consolidation. The next step is to ask AI to identify any misalignments in the blueprint vs the skeleton, with the latter being the SOT (source of truth)





...



---