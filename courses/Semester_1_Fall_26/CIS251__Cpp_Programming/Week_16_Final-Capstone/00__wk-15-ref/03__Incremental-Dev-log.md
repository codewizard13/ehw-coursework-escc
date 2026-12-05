# 🛠️ Incremental Development Log


> --- --- ---
> - **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
> - **Assignment:** Week 16 — Capstone: The Object-Oriented Logic & Architecture Challenge
> - **Author:** Eric L. Hepperle
> - **Program:** FINAL-CAPSTONE: Simple Election Simulator
> --- --- ---


## 📋 Initial Design and Planning


This project continues from the compile skeleton I created in Week 15. Before writing anything new, I reviewed all of the instructor feedback and noted the areas where I could improve. Here is a concise list of what was stated:


**Week 13 Feedback**


- The common `ttl` abbreviation for variable names reduces clarity. For this capstone assignment, I need to use explicit, descriptive names instead.
- I lost a point for warnings about signed/unsigned comparisons.


To make sure warnings get caught from now on, I updated the CodeRunner extension in my VS Code `settings.json` to compile with the `g++ -std=c++17 -Wall -Wextra -pedantic` options, like this:


```sh
"cpp": "cls && cd $dir && g++ -std=c++17 -Wall -Wextra -pedantic $fileName -o $fileNameWithoutExt && $dir$fileNameWithoutExt",
```


**Week 15 Feedback**


- **Design gap:** The plan should specify how `declareWinner()` receives the loaded votes and includes the newly recorded fourth vote. I don't fully understand what that means yet, so I'll ask Perplexity for clarity.
- **Unused parameters:** My placeholder functions had 7 unused parameters, which produced warnings. I didn't realize that would be an issue, but the instructor did say the code should compile without warnings.
- **Defunct test IDs:** The class plan refers to TEST IDs from an earlier draft that no longer exist.
- **Misleading placeholder:** The save placeholder prints "Vote recorded!" even though it writes to no file.


**My Own Questions**


- Should I use `clear()` or `reset()` anywhere in here?
- Should I use class destructors? Why or why not?

**Moving Forward**

The next step will be to start with compile skeleton and make everything work incrementally, piece-by-piece. The one challenge I will have is to be mindful of errors I encounter that could fulfill the Logic Problem Solving Capstone Guide and Final project checklist requirements.

From my reading, those requirements are basically:

**Must NOT Include**

- no logical flaws, edge-case crashes, or architecture I can't explain

**Must Include:**

- structured control flow: (eg, if/else, switch, loops)
- robust input validation so **user errors** don't crash my app
- custom functions using pass-by-reference and clean data structures (eg, vector, map, or custom structs)
- solves a non-trivial problem
- sound algorithmic logic
- structured data flow
- well-thought-out class hierarchies (where applicable)
- effective use of C++ Essentials 2 concepts: encapsulation, inheritance, polymorphism, chosen deliberately for logical reasons
- demonstrated ability to catch AI logic errors, handle edge cases, and refin code through active reasoning rather than blind copy-pasting
  
(At least 2 below, but confusing because caveat, AI Studio Capstone Guide says inheritance and polymorphism -- and thus virtual functions -- are optional):

- classes & objects: clean encapsulation of data and member functions
- inheritance: a logical base class with specialized derived classes
- Polymorphism & virtual functions: dynamic behavior overridden across derived classes to solve a specific architectural problem.

**Things I need to be on the look out for:**

- standardizing and finalizing my pseudocode/logic blueprint files into a single final blueprint
- summarizing and describing my app's architectural logic, class hierarchies, and design trade-offs
- a specific moment where Kiro or AI Studio first draft introduces a logical bug, edge-case failure, or inefficient design
- explain how i used my own reasoning to fix the prompt or correct the logic
- what complex rules, data flows , or game mechanics did I model?
- how did I break a large problem down into manageable classes, functions, and loops?
- how did I guide the AI assistant?
- what logical errors did I catch and fix myself
- what did i learn about software problem solving?
  
**Other Notes about the final code:**

[these are from the project checklist]


- Project compiles and runs from clean source.
- All required C++ features are present for a reason, not merely added to satisfy a checklist.
- Input validation and failure paths have been tested.
- File data can be created/read/updated as required.
- At least 10 documented test cases include expected and observed outcomes.
- No API keys, passwords, tokens, or private data are submitted.
- AI Studio prompts and verification notes are included.
- You can explain each major function/class and demonstrate how the program meets requirements.
- README and demonstration evidence are included.
DEecision: In my program, I am not using inheritance or polymorphism because it is not needed

## 🏗️ Incremental Implementation


...


---