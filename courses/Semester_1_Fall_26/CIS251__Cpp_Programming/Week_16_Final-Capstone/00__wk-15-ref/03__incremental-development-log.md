# 🛠️ Incremental Development Log

## 📘 Assignment Information

- **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
- **Assignment:** Week 15 — Capstone Preparation: Architecture, Integration, Documentation, and Demonstration
- **Author:** Eric L. Hepperle
- **Program:** Simple Election Simulator

## 📋 Initial Design and Planning

I chose an Election Simulator to demonstrate what I learned this semester in one small, explainable console program. Registered voters enter a three-word full name (no initials, no pipe character) with four tries, and the program checks it case-insensitively against `already_voted.txt`. Each valid voter picks Elvis Everton (Elf) or Denny Dwarfman (Dwarf), and one line (`Date | Time | Epoch | Full Name | Party`) is appended to that single data file. A `User` class protects the vote data. When the final registered voter votes, `declareWinner()` writes `election_results.txt` and `reportResults()` displays it. A tie goes against the last voter's party. The program uses no API keys or exotic dependencies. The cheat code and fraud log are deferred as [optional features](./12__Optional-Features-Roadmap.md).

Click here to read the [full original design approach](./05__Design-and-Planning-orig.md)

## 🏗️ Incremental Implementation

...

---
