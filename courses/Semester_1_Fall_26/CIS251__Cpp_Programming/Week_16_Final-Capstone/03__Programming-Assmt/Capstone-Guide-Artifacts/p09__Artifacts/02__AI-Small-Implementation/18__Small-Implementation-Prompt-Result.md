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