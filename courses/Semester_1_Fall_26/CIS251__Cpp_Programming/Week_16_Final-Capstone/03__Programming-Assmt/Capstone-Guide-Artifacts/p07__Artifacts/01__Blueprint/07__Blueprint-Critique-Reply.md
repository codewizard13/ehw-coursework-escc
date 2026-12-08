<!-- Custom stylesheet -->
<link rel="stylesheet" href="../../_css/main.css">

<!-- Site logo -->
![Site Logo](/_pix/logos/logo-ehw-kb-h32.png)

> [🏚️ README](../../../README.md) | [📁 Courses](../../index.md) | [📚 Vocabulary](../../Vocabulary.md) | [🗓️ Assignments Schedule](../Assignments_Schedule.md) | [🔖 Bookmark](#bookmark)

# 🧐 Blueprint Critique Reply: Google AI Studio

> --- --- ---
> - **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
> - **Assignment:** Week 16 — Capstone: The Object-Oriented Logic & Architecture Challenge
> - **Author:** Eric L. Hepperle
> - **Program:** FINAL-CAPSTONE: Simple Election Simulator
> - **AI Assistant:** Google AI Studio
> - **Blueprint Critique date:** 2026-12-06, 4:35 pm
> --- --- ---

> Below is the complete critique/design review from the assistant.  
> Prompt is here: [Blueprint Critique Prompt](./06__Blueprint-Critique-Prompt.md)


As a CIS 251 design reviewer, I checked your blueprint for ambiguities, potential invalid states, and missing boundary cases within the scope of our course topics (functions, references, arrays/vectors, strings, classes, file streams, and basic algorithms). Overall, your rule table (R1–R7), class invariant, and data dictionary give a solid starting point. Note also that the last sentence of your **Problem Statement** still contains a template prompt note about adding organizational context in your own words.

Below are the review questions for you to resolve, followed by a requirements-to-tests table.

---

## 1. Design Review Questions

### A. Ambiguities in Business Rules & Algorithm Flow
1. **R1 — Allowed Characters & Whitespace:**
   - **1.01** R1 forbids spaces and `|`, and enforces a 2–250 character length per name part. Should leading/trailing whitespace (such as tabs `\t` or accidental spaces around `" Jane "`) be trimmed before checking, or rejected outright?
   - **1.02** Are digits, punctuation (e.g., hyphens or apostrophes like `O'Connor`), or control characters allowed in `firstName` and `lastName`, or should validation restrict names to specific character sets?
   - **1.03** Since `fullName` joins two parts up to 250 characters each (up to 501 total), is there any maximum length limit on `fullName`?
2. **R2 — Existing Duplicates in the File:**
   - **2.01** What should happen if `votes_recorded.txt` already contains duplicate full names (e.g., from manual file editing) when `loadUsers` reads it? Should that trigger a malformed/invalid-file error, or load normally while still blocking any new vote from that name?
3. **R3 — Ballot Whitespace & Retry Constant:**
   - **3.01** If a voter types `" a "` or `"A "` with surrounding spaces, should whitespace be trimmed, or must raw input be strictly 1 character?
   - **3.02** Your narrative mentions an unimplemented `MAX_TRIES` constant, whereas the compact algorithm specifies single attempts for name and ballot input. For v1, are retries intentionally out of scope (single attempt), or do you plan to loop up to `MAX_TRIES`?
4. **R5 — Winner Check & Pseudocode Branching:**
   - **4.01** In your **Compact Algorithm**, `OTHERWISE party with most votes wins` is aligned with `IF count equals VOTER_BASE_TOTAL`, which reads as though a winner is declared even when `count` is 1, 2, or 3—directly contradicting R5. Did you intend `OTHERWISE` to sit *inside* the `count == VOTER_BASE_TOTAL` branch (as the non-tie case)?
   - **4.02** What should happen if `votes_recorded.txt` **already** has 4 or more valid votes when a user runs the program? Should the program close/refuse voting before accepting a 5th voter, or allow a 5th vote and simply skip the winner check (`5 != 4`)?
5. **R7 — Tie-Breaking & Equal Epochs:**
   - **5.01** You noted in R7: *"so should we address this??"* and added *"use input order to break equal-epoch ties"* in the algorithm. In practice, standard second-level timestamps will easily match if two runs happen within the same second (e.g., during automated testing or fast sequential runs). How do you want to define the tie-breaker?
     - **5.01.01** If records are appended sequentially to `votes_recorded.txt`, is the **second-to-last line in the file** always the second-to-last voter, or could out-of-order epochs exist in the file?
     - **5.01.02** If `VOTER_BASE_TOTAL` is ever changed during testing (for example, to `0`, `1`, or `2`), what happens if a tie rule is evaluated when fewer than 2 votes exist?

---

### B. Invalid States, Data Dictionary & Class/Function Boundaries
6. **Missing `ID` Definition:**
   - **6.01** Your record format is `ID|date|time|epoch|name|party`, yet `ID` does not appear in the **Data Dictionary** or in the **`User`** class responsibilities. What is `ID`'s type, valid range, persistence rule, and generation algorithm (e.g., sequential record number, or something else)?
7. **`User` Class Invariant & Lifecycle States:**
   - **7.01** You define the post-vote invariant for `User`, but what is the guaranteed initial state *before* `castVote()` is called (default/name constructor)?
   - **7.02** What prevents an invalid state transition if:
     - **7.02.01** `castVote()` is called a second time on a `User` who already voted?
     - **7.02.02** `recordVote()` is called on a `User` whose `alreadyVoted` flag is still `false`?
   - **7.03** When `loadUsers()` reconstructs `User` objects from `votes_recorded.txt`, how will those objects acquire their persisted `party`, `epoch`, `date`, `time`, and `alreadyVoted` state without bypassing class encapsulation or overwriting timestamps with the current time?
8. **Data Synchronization & Redundant File Reads:**
   - **8.01** In the compact algorithm, `loadUsers()` reads `votes_recorded.txt` into `users`, then `recordVote()` appends the new voter to the file, and then the program re-opens the file to count votes (`getTotalVotes`), while `declareWinner()` has no documented parameters.
   - **8.02** How will `declareWinner()` receive its vote data—by accepting the `users` vector via `const` reference, or by re-reading the file?
   - **8.03** If `declareWinner()` uses `users`, remember that `currentUser` was not added to `users` after `recordVote()` succeeded—leaving `users` one vote short. Conversely, if `loadUsers()` already reads and validates every record, what is the distinct purpose of `getTotalVotes()` re-reading the same file?
9. **Parameter Passing & Function Return Contracts:**
   - **9.01** Which functions will use reference parameters (`&` or `const &`) to avoid unnecessary string/vector copies and to return multiple outcomes (for example, `readLine`, `loadUsers`, `hasVoted`, `declareWinner`)?
   - **9.02** How will `loadUsers` distinguish between a **missing file** (valid empty first run) and a **malformed or unreadable file** (error)? A plain boolean return cannot separate "missing" from "unreadable" vs "malformed" unless paired with an error state or integer status code.

---

### C. File Stream & Input Boundary Cases
10. **Missing vs. Empty vs. Unreadable File (R6):**
    - **10.01** Using standard C++ file streams (`ifstream`), opening a file that does not exist and opening an existing file without read permissions both fail the stream open check. Within our file-stream tools, how will your design distinguish an empty first run (missing file) from a permissions/read error?
    - **10.02** What should happen if `votes_recorded.txt` exists and is **0 bytes** (empty)? R6 specifies a *missing* file is an empty first run, while `getTotalVotes` groups *missing/empty* as `0`. Should a 0-byte file be treated as valid (0 votes) or an error?
    - **10.03** How should a trailing newline at the end of the file (normal) be distinguished from blank/whitespace-only lines in the middle or end of the file (potentially malformed)?
11. **Exact Criteria for a "Malformed Record":**
    - **11.01** Your TODO asks for a policy on malformed lines. For `ID|date|time|epoch|name|party`, which specific checks make a record valid vs. malformed?
      - **11.01.01** Exact number of `|` delimiters (5 delimiters / 6 fields—no missing or extra fields)?
      - **11.01.02** Valid `ID` format/value?
      - **11.01.03** Valid `date` and `time` format (non-empty, no `|`)?
      - **11.01.04** Valid `epoch` (digits only, non-negative `long`, within valid range)?
      - **11.01.05** Valid `name` (does a stored `fullName` still have to satisfy R1's 2–250 length per part and single-space separation)?
      - **11.01.06** Valid `party` (must it match `"Elves"` or `"Dwarves"` strictly with exact casing)?
12. **Appending & Write Failure Boundaries (R4):**
    - **12.01** If an existing `votes_recorded.txt` does not end with a newline character (`\n`), appending a new record could join two lines together and corrupt the file. How will `recordVote()` guarantee the new record starts on its own line?
    - **12.02** How will `recordVote()` verify that the write actually succeeded before returning success (checking stream state after output/flush/close)?
13. **Input Stream Termination (`EOF`):**
    - **13.01** What should the program display and return if standard input reaches `EOF` (e.g., Ctrl+Z / Ctrl+D or piped input ending early) during `firstName`, `lastName`, or ballot entry?

---

## 2. Requirements-to-Tests Traceability Table

| Rule / Req | Test ID | Scenario & Condition | Input / Precondition | Expected Outcome |
|---|---|---|---|---|
| **R1** | T-R1-01 | Valid minimum & maximum name lengths | `firstName` = 2 chars, `lastName` = 250 chars (no spaces or `\|`) | Accepted; `fullName` formed with one space |
| **R1** | T-R1-02 | Name part too short (boundary: 1 char or empty) | `firstName` = `"J"`, `lastName` = `"Doe"` (or `""`) | Rejected with validation error; stops without recording |
| **R1** | T-R1-03 | Name part too long (boundary: 251 chars) | `firstName` = 251-char string, `lastName` = `"Doe"` | Rejected with validation error; stops without recording |
| **R1** | T-R1-04 | Disallowed space or pipe in name part | `firstName` = `"Mary Jane"` or `"Ja\|ne"` | Rejected with validation error; stops without recording |
| **R1 / EOF** | T-R1-05 | Input stream ends prematurely (`EOF`) | `EOF` triggered during first or last name read | `readLine` reports failure; program reports error and stops cleanly |
| **R2** | T-R2-01 | Case-insensitive duplicate voter | File has `"Jane Doe"`; user enters `"jANE"`, `"dOE"` | Duplicate detected by `hasVoted`; vote blocked before ballot |
| **R2** | T-R2-02 | Distinct name sharing first or last name | File has `"Jane Doe"`; user enters `"John"`, `"Doe"` | Not a duplicate; proceeds to ballot |
| **R3** | T-R3-01 | Valid ballot selections (both cases) | Inputs `'A'`, `'a'`, `'B'`, `'b'` in separate runs | `'A'`/`'a'` sets `"Elves"`; `'B'`/`'b'` sets `"Dwarves"`; post-vote invariant holds |
| **R3** | T-R3-02 | Invalid ballot character or multi-char input | Inputs `"C"`, `"AB"`, `""`, `" a"` | Rejected; `castVote` rejects or length check fails; stops without recording |
| **R4** | T-R4-01 | Write failure during `recordVote` | File is read-only or write stream fails | Error reported; vote is **not** counted; no winner check triggered |
| **R5** | T-R5-01 | Vote count below `VOTER_BASE_TOTAL` (1, 2, or 3) | File has 2 records; 3rd valid vote recorded (total = 3) | Vote recorded and counted; **no** winner declared |
| **R5** | T-R5-02 | Vote count reaches `VOTER_BASE_TOTAL` (4) with clear majority | File has 3 records (2 Elves, 1 Dwarves); 4th votes Elves (3–1) | Vote recorded; count = 4; `"Elves"` declared winner |
| **R5** | T-R5-03 | Vote count already at or above `VOTER_BASE_TOTAL` | File already contains 4 valid records before run starts | *(Depends on your Q5 decision)* Either election closed immediately or vote skipped from winner trigger |
| **R6** | T-R6-01 | First run with missing vote file | `votes_recorded.txt` does not exist | `loadUsers` succeeds with 0 records; voter proceeds; file created on save |
| **R6** | T-R6-02 | Existing empty file (0 bytes) vs. trailing newline | `votes_recorded.txt` is 0 bytes, or has valid lines + final `\n` | *(Depends on your Q10 decision)* Treated consistently per policy without false malformed error |
| **R6** | T-R6-03 | Malformed record — wrong field count or delimiter | Line has 4 or 6 `\|` delimiters, or empty field | Error reported; stops immediately; does not count damaged file |
| **R6** | T-R6-04 | Malformed record — invalid field values | Line has non-numeric `epoch`, unknown `party` (`"Orcs"`), or invalid `name` | Error reported; stops immediately; does not proceed to ballot/winner |
| **R7** | T-R7-01 | 2–2 tie with distinct chronological epochs | Epochs 100 (Dwarves), 200 (Elves), 300 (Elves), 400 (Dwarves) | Second-to-last by epoch is epoch 300 (`Elves`); `"Elves"` wins |
| **R7** | T-R7-02 | 2–2 tie where last two votes share equal epoch | Epochs 100 (Elves), 200 (Dwarves), 300 (Elves), 300 (Dwarves) | *(Depends on your Q5 decision)* Tie-breaker uses deterministic rule (e.g., file/input order -> `Elves`) |
| **Invariant** | T-INV-01 | `User` pre-vote vs. post-vote state protection | Construct `User`, attempt `recordVote` before `castVote`, or call `castVote` twice | *(Depends on your Q7 decision)* Invalid transitions prevented; `alreadyVoted`, `party`, `epoch`, `date`, `time` stay consistent |

---

Once you decide on the answers to the questions above (especially `ID` ownership, how `declareWinner` accesses the 4th vote, `VOTER_BASE_TOTAL` overflow behavior, and malformed-line rules), your blueprint will be ready to guide implementation cleanly.