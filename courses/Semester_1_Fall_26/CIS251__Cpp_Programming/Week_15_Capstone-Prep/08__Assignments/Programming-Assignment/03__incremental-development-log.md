# 🛠️ Incremental Development Log

## 📘 Assignment Information

- **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
- **Assignment:** Week 15 — Capstone Preparation: Architecture, Integration, Documentation, and Demonstration
- **Author:** Eric L. Hepperle
- **Program:** Simple Election Simulator, v1.01

## 📋 Initial Design and Planning

I chose an Election Simulator to demonstrate what I learned this semester in one small, explainable console program. Registered voters enter a three-word full name (no initials, no pipe character) with four tries, and the program checks it case-insensitively against `already_voted.txt`. Each valid voter picks Elvis Everton (Elf) or Denny Dwarfman (Dwarf), and one line (`Date | Time | Epoch | Full Name | Party`) is appended to that single data file. A `User` class protects the vote data. When the final registered voter votes, `declareWinner()` writes `election_results.txt` and `reportResults()` displays it. A tie goes against the last voter's party. The program uses no API keys or exotic dependencies. The cheat code and fraud log are deferred as [optional features](./12__Optional-Features-Roadmap.md).

Click here to read the [full original design approach](./05__Design-and-Planning.md)

## 🏗️ Incremental Implementation

### 1. Planning and Design Documents

I started with pencil and paper. I sketched a rough pseudocode algorithm and listed the functions, constants, decision trees, error messages, and classes I would need. Once the logic looked mostly sound, I typed my notes into the **[algorithm (rough draft)](./02__Algorithm-ROUGH-DRAFT.md)**.

I then gave that draft to Perplexity and asked it to tighten, structure, and organize it into the **[algorithmic blueprint](./10__Algorithmic-Blueprint.md)**. I told it to ask me about anything unclear. It asked many questions, and I answered them (e.g., clarified that REGISTERED_VOTERS_TTL should initialize at 4).

I used the blueprint as the basis for a new design and planning document. The two design files have different jobs:

- **[Design and Planning (original)](./05__Design-and-Planning-orig.md):** This stays unchanged. It documents my original thinking.
- **[Current design and planning document](./15__Design-and-Planning-WIP.md):** This always reflects the current design and will become the basis for the README.
- **[Incremental development log](./03__incremental-development-log.md):** This file tracks the major changes between phases and my though process.

### 2. Compile Skeleton

I began creating the compile skeleton `.cpp` file incrementally. It contains:

- A file header comment
- These includes: `<iostream>`, `<string>`, `<ctime>`, `<iomanip>`, `<fstream>`, `<vector>`, `<algorithm>`
- `using namespace std;`
- Pre-`main()` TODO placeholders for the `User` class, global variables, constants, and function prototypes
- An empty `int main()` that returns 0

### 3. Welcome and Close Functions

I added `void displayWelcome()` and `void displayClose()`. `main()` calls them in order, and the program prints start and end banners.

**Design decision:** All functions get a prototype before `main()`, and the function bodies go after `main()`.


### 4. Blah ...

At this stage we'll assume the name is valid and the user didn't vote already. I'm want to just display the vote menu next. Yes - it displays a simple message.

After examining the blueprint Perplexity helped me make based on the algorithm I created manually, I asked copilot to explain something that was unclear to me: clarify the difference between the castVote() and recordVote(). Copilot explained that castVote stores the vote value in the object property, whereas record vote writes to file.

Then I added to the skeleton `bool castVote()`, and `bool recordvote()` -- by returning bool we can use a conditional based on whether it returns true (is successssful?).

### 5. ...

Then I decided to do a 180 and reverse course and instead of typing and testing everything purely stricly incrementally, I decided to rewrite the skeleton as full as possible based on my handwritten code. Then I will have AI analyze it for completeness if needed, but maybe I won't need AI TO do that. We'll see.

After adding that stuff ...  the next thing I did was look up how to use <ctime> to log date and time in my votesRecord.txt file (I changed the name to be more semantically accurate). I found this Kenny Yip Coding video that was very helpful: https://www.youtube.com/watch?v=LhJyQZVDQpQ.

#GOTCHA: `User.castVote()` gives compile error "expected unqualified-id before '.' token. 

![alt text](image.png)

#SOLVED: Gemini said the error is because User is a class name not an object instance. Created a current user instance later on that solved it.

