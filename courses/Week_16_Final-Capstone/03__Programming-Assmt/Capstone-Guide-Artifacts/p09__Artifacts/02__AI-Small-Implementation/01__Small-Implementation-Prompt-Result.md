<!-- Custom stylesheet -->
<link rel="stylesheet" href="../../_css/main.css">

<!-- Site logo -->
![Site Logo](/_pix/logos/logo-ehw-kb-h32.png)

> [🏚️ README](../../../README.md) | [📁 Courses](../../index.md) | [📚 Vocabulary](../../Vocabulary.md) | [🗓️ Assignments Schedule](../Assignments_Schedule.md) | [🔖 Bookmark](#bookmark)

# 🗳️ Prompt Guide — Plan and Generate #2 — Generate a small C++ implementation

> --- --- ---
> - **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
> - **Assignment:** Week 16 — Capstone: The Object-Oriented Logic & Architecture Challenge
> - **Program:** FINAL-CAPSTONE: Simple Election Simulator

> - ### **Deliverable:** Prompt Guide, p. 9 #2 — Generate a small C++ implementation

> - **Author:** Eric L. Hepperle
> - **Date Created:** 2026-12-08, 7:39 am
> --- --- ---

> This is one of many deliverables based on the assignment steps from page 9 of the [AI Studio Capstone Guide PDF](../01__Getting-Started/CIS_251_AI_Studio_Capstone_Guide.pdf) (aka, "_The Object-Oriented Blueprint & C++ Problem Solver_")

## **#PROMPT:**

> - **#NOTE:** I was doing this at night and it was unclear to me whether or not I was supposed to paste things in the brackets, or whether that was the job of the AI. I decided this was a classic case of me overcomplicating things, and concluded the AI is supposed to fill in these blanks. But this morning I noticed the instructions at the top of p9 say "Replace all bracketed text with your own decisions", so later in the discussion I start from scratch with that approach. But, following is my true, faithful approach and thought process.

> - **Attachements**: Here's the list of attachments I submitted with the prompt:
>   - **[Blueprint (one-page, simplified)](../01__AI-Blueprint-Critique/14__Blueprint_Simplified.md)**

```md
Act as my C++ implementation assistant in Google AI Studio. Build from my
approved blueprint specification (attached), not a new product idea.

User/problem: [describe]. Rules and invariants: [list]. Data dictionary:
[paste]. Classes/functions with parameters and results: [paste]. Loop and exit
policy: [describe]. File format and failure policy: [describe]. Acceptance tests
with my expected outputs: [paste]. Generate standard C++ console code for my
course compiler. No web framework, runtime Gemini API, database, or paid
service. Use only course-covered concepts. Include private state, constructors,
focused functions, a justified reference parameter, a collection, and file
read/write. First list ambiguities and proposed files; wait for my answers. Then
implement incrementally. Return each filename with its code, a build command,
and a short requirement-to-function mapping. Do not claim tests passed unless
actually executed; label unrun tests as proposed.
```

## **REPLY #1 FROM GEMINI:**

Based on your attached **`14__Blueprint_Simplified.md`** and the implementation prompt constraints, I have **not** generated any C++ code yet. Below are the ambiguities that need your confirmation (including areas where `14__Blueprint_Simplified.md` simplifies details from your earlier Blueprint v2 decisions or leaves prompt placeholders unfilled) and the proposed file layout.

---

## 1. Ambiguities to Clarify Before Implementation

1. **`14__Blueprint_Simplified.md` vs. Full Blueprint v2 Scope:**
   - The attached file notes *"Simplified blueprint, not the full v2 specification."* Should I implement **only** the simplified rules stated in `14__Blueprint_Simplified.md`, or include the full v2 details we established earlier (specifically: configurable `trim(" \t")` on input and `trim("\r")` on file lines, `"admin"` shortcut skipping `lastName`, `100`-series vs. `500`-series diagnostics, `ID` bounds `1` to `2 * VOTER_BASE_TOTAL`, equal-epoch `ID` tie-breaking, and newline-safe/stream-verified `recordVote()`)?
2. **Value of `MAX_TRIES`:**
   - `MAX_TRIES` is referenced in Rules 1 & 3 and the pseudocode, but no numeric constant value is specified in `14__Blueprint_Simplified.md`. What integer value should `MAX_TRIES` use (e.g., `3`)?
3. **Course Compiler, OS, & C++ Standard:**
   - Which compiler and C++ standard will you compile with (for example, `g++ -std=c++17` on MinGW/Linux/macOS, or Visual Studio MSVC `cl.exe`)? This determines the exact build command and how timestamp formatting (`std::localtime` vs. `localtime_s`) is written cleanly without compiler warnings.
4. **Single-File vs. Multi-File Submission:**
   - Your simplified blueprint mentions `Election-Sim.cpp excluded`. Does your CIS 251 submission require a **single** `.cpp` file (`Election-Sim.cpp`), or a **multi-file** OOP structure (separate `.h` and `.cpp` files)?
5. **Exceptions vs. Return/Status Codes (Course Scope):**
   - Your prompt specifies *"Use only course-covered concepts"*, while earlier v2 notes included throwing exceptions for `admin` (`500`-series). Have `try`/`catch` and standard exceptions (`std::runtime_error`) been covered in your course, or should I handle `admin` vs. voter errors purely using status codes/`enum class` + `SystemMessage` lookup without `throw`/`catch`?
6. **`admin` Mode Exact Behavior:**
   - Is `"admin"` matched case-sensitively (`"admin"`) or case-insensitively?
   - When `"admin"` is entered on a **healthy** file (0–4 votes), should it display the formatted file contents plus vote totals/winner status if `users.size() == 4`, then exit?
   - When `"admin"` is entered on a **malformed or overflowed (`>= 5`)** file, should it display the detailed `500`-series error message *and* the raw file contents read-only?
7. **`ID`, Date/Time Format, & `security_log.txt` Format:**
   - Should `ID` start at `1` for the first recorded vote (`1, 2, 3, 4`, with `0` reserved for an unsaved `User` in memory)?
   - Are `dateVotedStr` (`YYYY-MM-DD`), `timeVotedStr` (`HH:MM:SS`), and `voteEpoch` (`time(nullptr)`) generated using local system time?
   - What exact format do you want for lines written to `security_log.txt` (e.g., `date|time|epoch|reason`)?
   - Should interactive duplicate attempts by a normal voter (Rule 2 on a clean file) or premature `EOF` be logged to `security_log.txt`, or only file-integrity/tampering/overflow issues (`>= 5` votes, malformed lines, in-file duplicates, wrong `party` casing)?
8. **Exact Error Messages & Acceptance Test Expectations:**
   - You left `[paste]` placeholders for the data dictionary, classes/functions, and acceptance tests, and the two **Hand predictions** lines in `14__Blueprint_Simplified.md` are blank (`____________`). Do you want me to supply exact wording for the `100`-series / `500`-series `SystemMessage` dictionary and a **proposed** set of console acceptance tests (clearly labeled as unrun/proposed), or do you have specific expected output strings you want matched verbatim?

---

## 2. Proposed File Architecture

Depending on your answer to **#4**, here are the two clean C++ file layouts I propose:

### Option A — Multi-File OOP Layout *(Recommended if multiple files are allowed)*
- **`User.h` & `User.cpp`**
  - `User` class with private state (`id`, `fullName`, `party`, `alreadyVoted`, `voteEpoch`, `dateVotedStr`, `timeVotedStr`), pre-vote default constructor, loader constructor (for restoring persisted records), `castVote(char)`, `recordVote(const std::string& filename, unsigned int nextId)`, and `const` getters.
- **`SystemMessage.h` & `SystemMessage.cpp`**
  - Scoped `enum class MessageAudience` (`Voter`, `Admin`), `SystemMessage` class (`code`, `audience`, `text`), centralized `buildSystemMessages()` collection (`100`-series & `500`-series), and lookup helper.
- **`ElectionHelpers.h` & `ElectionHelpers.cpp`**
  - Shared constants (`MIN_NAME_PART_LENGTH`, `MAX_FIRST_NAME_LENGTH`, `MAX_LAST_NAME_LENGTH`, `MAX_FULL_NAME_LENGTH`, `VOTER_BASE_TOTAL`, `MAX_TRIES`, `VOTES_RECORD_FILENAME`, `SECURITY_LOG_FILENAME`).
  - Focused functions with explicit reference semantics: `trim`, `readLine`, `isValidNamePart`, `isValidFullName`, `loadVoteRecordsFile`, `hasVoted`, `declareWinner`, `logSecurityEvent`, and `displayAdminFileView`.
- **`Election-Sim.cpp` (or `main.cpp`)**
  - Program entry point coordinating the voter/`admin` flow, `MAX_TRIES` input loops, single-load `vector<User> users` cache, ballot recording, and election results display.

### Option B — Single-File Layout *(If your course requires one `.cpp` file)*
- **`Election-Sim.cpp`**
  - Contains all constants, `MessageAudience`, `SystemMessage`, `User`, helper functions, and `main()` cleanly organized into top-to-bottom sections in one file.

---

I am waiting for your answers to items **1–8** (and your choice of **Option A** or **Option B**) before starting incremental implementation.

- - - - - - 

## **#MY PROMPT #2:**

```md
I'm attaching the full Blueprint v2 spec for reference and clarity. It should
clear up some questions.
```

## **#REPLY #2 FROM GEMINI:**


Thank you—`12__Blueprint__v2.md` resolves most of the earlier questions. Before I begin incremental C++ implementation, here is what `Blueprint v2` confirmed, the **four small details still open**, and the updated **proposed file layout** aligned to v2.

---

## 1. Ambiguities Resolved by `12__Blueprint__v2.md`

- **Full v2 scope confirmed:** Single-pass caching (`users`), `trim(" \t")` on input and `trim("\r")` on file lines, `"admin"` read-only mode, `100`–`199` vs. `500`–`599` dictionary codes, `ID` (`0` unsaved; `1` to `2 * VOTER_BASE_TOTAL` sequential starting at `1`), equal-epoch `ID` tie-breaker, newline-safe append + `flush()`/`close()` verification, and `getTotalVotes()` retired.
- **Exception handling confirmed:** `try`/`catch` is explicitly used for load/integrity/duplicate-in-file/overflow errors (`500`-series `Malformed File Exception [code]: description` for `admin`; `100`-series vague message for regular voters).
- **Security logging triggers confirmed:** Logged on load/unreadable/malformed records, non-sequential/invalid `ID`, duplicate names inside the file, suspect `party` casing, and `>= VOTER_BASE_TOTAL + 1` overflow (`"total votes recorded exceeds voter base"`). Normal `== 4` closed election and interactive duplicates are not security-logged.

---

## 2. Remaining Open Items (4 Quick Confirmations)

1. **Exact value of `MAX_TRIES`:**
   - `12__Blueprint__v2.md` lists `MAX_TRIES` as *"Positive integer (configured retry cap)"* without a specific number. Should I set `MAX_TRIES = 3`?
2. **File layout — Multi-File (Option A) vs. Single-File (Option B):**
   - Should I implement the **Multi-File OOP layout** (Option A below) or a **Single-File `Election-Sim.cpp`** (Option B below) for your CIS-251 submission?
3. **Course compiler & C++ standard:**
   - Which compiler/environment are you using (e.g., `g++ -std=c++17` on MinGW/MSYS2/Linux/macOS, or Visual Studio MSVC `cl.exe`)? This determines the exact build command and safe local-time formatting (`std::localtime` vs. `localtime_s`) without warnings.
4. **Minor edge-case defaults (confirm or adjust):**
   - **`"admin"` casing:** `12__Blueprint__v2.md` states `IF firstName equals "admin"`—should this remain strict lowercase `"admin"`?
   - **R9 (`admin` EOF stage):** Because `"admin"` skips `lastName` and ballot input, EOF at `firstName` occurs before `admin` is known and will show the `100`-series EOF message. Is that acceptable?
   - **Timestamp & `security_log.txt` format:** Confirm `YYYY-MM-DD` for `dateVotedStr`, `HH:MM:SS` (local time) for `timeVotedStr`, and `date|time|epoch|details` for lines appended to `security_log.txt`.

---

## 3. Proposed Files (Updated for `12__Blueprint__v2.md`)

### Option A — Multi-File OOP Layout *(Recommended for OOP Capstone)*
1. **`SystemMessage.h` & `SystemMessage.cpp`**
   - `enum class MessageAudience { Voter, Admin }`
   - `class SystemMessage` (`code`, `audience`, `message`)
   - `buildSystemMessages()` (centralized `100`-series & `500`-series dictionary) and `getSystemMessage(const std::vector<SystemMessage>&, int)`
2. **`User.h` & `User.cpp`**
   - `class User` with private `id`, `fullName`, `party`, `alreadyVoted`, `voteEpoch`, `dateVotedStr`, `timeVotedStr`
   - Pre-vote constructor (`User(const std::string& fullName)`) and historical loader constructor
   - `castVote(char choice)`, `recordVote(const std::string& filename, unsigned int nextId)` (newline-safe append + stream verification after write/`flush`/`close`), and `const` getters
3. **`ElectionHelpers.h` & `ElectionHelpers.cpp`**
   - All v2 constants (`MIN_NAME_PART_LENGTH = 2`, `MAX_FIRST_NAME_LENGTH = 20`, `MAX_LAST_NAME_LENGTH = 40`, `MAX_FULL_NAME_LENGTH = 60`, `VOTER_BASE_TOTAL = 4`, `MAX_TRIES`, `VOTES_RECORD_FILENAME`, `SECURITY_LOG_FILENAME`)
   - `trim`, `readLine`, `isValidNamePart`, `isValidFullName`, `isMalformedFile` / `loadVoteRecordsFile`, `logSecurityEvent`, `hasVoted`, `declareWinner`, `displayAdminFileView`
4. **`Election-Sim.cpp`**
   - `main()` implementing the exact v2 Compact Algorithm flow

### Option B — Single-File Layout
1. **`Election-Sim.cpp`**
   - All constants, `MessageAudience`, `SystemMessage`, `User`, helper functions, and `main()` organized cleanly in one file.

---

Reply with your choices for **1–4** (or simply say *"use defaults + Option A"* or *"use defaults + Option B"*), and I will begin incremental implementation starting with the core data/message classes.

- - - - - -

## **#MY PROMPT #3:**

> - **#NOTE:** This reply clarifies the open items from Gemini's previous reply:

**Answers:**

- **2.01:** Yes, const unsigned int MAX_TRIES = 3
- **2.02:** Multi-File layout
- **2.03:** g++ -std=c++17 -Wall -Wextra -pedantic
- **2.04.01:** For simplicity, accept ANY CASE for the admin account. The important part is how to handle admin being a single string when all other names require two strings to be valid. If firstname is lowercase("Admin") and lastname is blank, then load the read-only admin User. Remember, admin user is never logged to the voters record file.
- **2.04.02:** Yes, acceptable.
- **2.04.03:** NO. Timestamp format should be: 'F j, Y g:i:s a T' (works in PHP) (Note this as an an example of me rejecting an AI suggestion, to record in a new ai assistance log doc). Thus,
  -  `dateVotedStr` format is `F j, Y`
  -  `timeVotedStr` format is `g:i:s a T`
  -  And no, the security log entries should begin with an event ID column `EID` starting with sequential event/incident numbering at 1 and auto-increment by 1. So, `EID|date|time|epoch|type|details`. Type should be like if it was a duplicate entry found in the file vs if a voter that already voted tries to login again vs if a blank line if found in the middle of the voter records file, etc.

- **3:** Option A

- - - - - -

> - **NOTE:** Gemini's reply was to list multiple sequential "single-implementation" files and it got confusing. I'm going to try to wrangle him in by starting over again with v3 and manually entering the implementation prompt bracket info.
