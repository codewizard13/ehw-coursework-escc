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


## 🏗️ Incremental Implementation


...


---