# 📋 Initial Design and Planning

- **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
- **Assignment:** Week 15 — Capstone Preparation: Architecture, Integration, Documentation, and Demonstration
- **Author:** Eric L. Hepperle
- **Program:** Simple Election Simulator

---

I chose an Election Simulator for the Week 15 capstone preparation. It lets me use most of what I learned this semester in one small program: structs and classes, vectors, text-file input and output, search algorithms, functions, input validation, and defensive guard clauses. Voting also has clear rules, such as one vote per person and a fixed winner format. That made it easy to write down precise rules and test them. The goal is a console program I can fully explain, not a large one.

I first wrote the pseudocode algorithm by hand with pencil and paper. I sketched the basic program flow, inputs and outputs, modules, constants, decision trees, and files. I then typed that draft up as the Algorithmic Blueprint. The program works like this:

1. It shows a welcome banner and asks for the voter's full name (no initials, spaces allowed, 250 characters maximum).
2. It loads `already_voted.txt` into a vector of `User` structs. It then searches the vector with an `<algorithm>` function, case-insensitively, to see whether the name is already there.
3. If the name is found, it displays "Sorry, but our records show you have already voted" and ends. Otherwise it shows a ballot with two choices: A) Elvis Everton (Elf) or B) Denny Dwarfman (Dwarf).
4. `recordVote(user)` appends the name to the chosen party's vote file (`votes_for_elves.txt` or `votes_for_dwarves.txt`) and to `already_voted.txt`. If it succeeds, the program thanks the voter and ends.
5. After each vote, if `REGISTERED_VOTERS_TTL` equals the number of recorded voters, the election ends. `declareWinner()` writes the winner and the statistics to `election_results.txt`, and `reportResults()` reads that file back and displays it.

This program uses no API keys, paid-tier services, databases, web frameworks, or runtime AI calls. It also avoids raw pointers, manual `new`/`delete`, and templates. It uses only standard C++ and concepts covered in CIS 251. The code will be generated with AI assistance, but I will compile, test, and explain every part of it myself.

**Design rules and decisions**
- **Rules:** There is no party affiliation requirement. Each person gets exactly one vote. Every input is validated with guard clauses.
- **Privacy:** Regular users are never shown the registered-voter total or how many people have voted, so nobody can game the outcome.
- **Results file:** `election_results.txt` is treated as read-only once a winner is declared. It holds the winner, the vote counts for each party, and percentages to two decimals.
- **Open question:** I want an even voter total so the percentages come out even. That may be impractical, so I need to decide whether to allow odd totals and handle the decimals.

**Special feature and optional scope**
- **Cheat code:** If the final voter is named "Rumplestiltskin", the Dwarves win even if the Elves won the count. The program then appends a notice to the results file. It does not append the notice if the Dwarves won fairly.
- **Fraud log (optional):** On a third attempt to vote again under the same name, the program writes the name and a `<ctime>` timestamp to a fraud log. I will drop this feature if it adds too much complexity.

**Expected output**
- **Program output:** A voter sees a banner, a name prompt, and either the ballot followed by a thank-you message or an "already voted" rejection. When the final voter has voted, the program writes `election_results.txt` with the winner, the vote counts, the two-decimal percentages, and the cheat-code note when it applies. It then displays those results and an end-of-program message.

