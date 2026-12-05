# 🛠️ Incremental Development Log

> --- --- ---
> - **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
> - **Assignment:** Week 16 — Capstone: The Object-Oriented Logic & Architecture Challenge
> - **Author:** Eric L. Hepperle
> - **Program:** FINAL-CAPSTONE: Simple Election Simulator
> --- --- ---

## 📋 Initial Design and Planning

This project continues from the compile skeleton I created in wk 15. But the first thing I did was review all the instructor feedback and note any areas for improvement. Heres a concise list of what was stated:

**Week 13 Feedback**

- the common `ttl` variable naming tag abbreviation reduces clarity, so I guess for this assignment I need to avoid that and use explicity. I noted that there was a similar point dockage for warnings in assmt 15.

At this point, in order to ensure warnings are caught, I updated my VSCODE settings.json for CodeRunner extension to add the `g++ -std=c++17 -Wall -Wextra -pedantic` options??like this:

```sh
"cpp": "cls && cd $dir && g++ -std=c++17 -Wall -Wextra -pedantic $fileName -o $fileNameWithoutExt && $dir$fileNameWithoutExt",
```

**Week 15 Feedbacdk**

- Design gap: plan should specify how `declareWinner()` receives the loaded votes and inclues the newly recorded fourth vote. I don't 100% understand what that means, so I'll ask Perplexity for clarity.
- 7 unused parameters in my placeholder functions -- didn't realize that would be an issue, but instructor did say it should compile without warnings
- Class plan refers to defunct TEST IDs from earlier draft
- Save placeholder prints "Vote recorded!" though it writes to no file


**My Own Questions**

- Should I use clear() or reset() anywhere in here?
- Should I use class destructors -- why or why not?

## 🏗️ Incremental Implementation

...

---
