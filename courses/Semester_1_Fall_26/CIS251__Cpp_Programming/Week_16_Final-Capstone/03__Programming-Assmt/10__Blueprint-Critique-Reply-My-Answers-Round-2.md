<!-- Custom stylesheet -->
<link rel="stylesheet" href="../../_css/main.css">

<!-- Site logo -->
![Site Logo](/_pix/logos/logo-ehw-kb-h32.png)

> [🏚️ README](../../../README.md) | [📁 Courses](../../index.md) | [📚 Vocabulary](../../Vocabulary.md) | [🗓️ Assignments Schedule](../Assignments_Schedule.md) | [🔖 Bookmark](#bookmark)

# 🧐 Blueprint Critique Reply — (Round 2): Google AI Studio

> --- --- ---
> - **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
> - **Assignment:** Week 16 — Capstone: The Object-Oriented Logic & Architecture Challenge
> - **Author:** Eric L. Hepperle
> - **Program:** FINAL-CAPSTONE: Simple Election Simulator
> - **AI Assistant:** Google AI Studio
> - **Blueprint Critique date:** 2026-12-07, 7:33 pm
> --- --- ---

> Below is my reply to **[Gemini's round 2 reply/recommendations](./09__Blueprint-Critique-Reply-Round-2.md)**, authorizing the recommended updates and directing Gemini to create a prompt to update the **Blueprint__v1.md** doc as new file `v2`.  The generated prompt follows.

## MY REPLY:

```md
#PROMPT:

The described update plan looks great. Create a complete structured prompt that
Copilot in VSCODE can run on my codebase to update all relevant files based on
my starter prompt and your recommendations. I agree to all your recommended
options. Ensure no specific detail required to clearly communicate the desired
changes to the assistant with zero ambiguity are discarded -- all details should
be preserved - none should be discarded/summarized/compressed/truncated!

MY STARTER PROMPT:

Given the following folder tree, use the below prompt to generate a revised
version of Blueprint__v1 as 12__Blueprint__v2.md based on the requirements and
context below. Do not edit any other file at this point.

FOLDER TREE:

[LEAVE THIS PLACEHOLDER!]

BLUEPRINT UPDATE PROMPT:

[PROMPT_PLACEHOLDER - replace with actual prompt...]
```


## GEMINI'S REPLY TO ME:


>Here is the complete, self-contained structured prompt ready to paste into VS Code Copilot, preserving your starter prompt, your `[LEAVE THIS PLACEHOLDER!]` marker, and every single agreed decision, constant, rule, edge case, and architectural constraint without truncation or summarization:

**#PROMPT:**

Given the following folder tree, use the below prompt to generate a revised version of Blueprint__v1 as `12__Blueprint__v2.md` based on the requirements and context below. Do not edit any other file at this point.

FOLDER TREE:

```sh
FS ...CIS251__Cpp_Programming\Week_16_Final-Capstone> 
Folder PATH listing for volume OS
Volume serial number is 4832-7B9C
C:.
│   Shortcut - EH_TMPL_Assmt-ZIP-File-Naming-Conventions_01.md.lnk
│   Shortcut - Notes_Cisco_Netacad_Cpp.lnk
│   
├───00__wk-15-ref
│       00__Instructions.md
│       05__Design-and-Planning-orig.md
│       08__AI-Assistance-Log.md
│       12__Optional-Features-Roadmap.md
│       15__Design-and-Planning-WIP.md
│       
├───01__Getting-Started
│       02__Logic-Problem-Solving-Capstone-Guide.md
│       03__Final-Project-Checklist.md
│       CIS_251_AI_Studio_Capstone_Guide.pdf
│       _purpose.txt
│       
└───03__Programming-Assmt
        02__Algorithmic-Blueprint-UNAB.md
        03__Class-Func-Plan.md
        04__Incremental-Dev-log.md
        05__Blueprint__v1.md
        06__Blueprint-Critique-Prompt.md
        07__Blueprint-Critique-Reply.md
        08__Blueprint-Critique-Reply-My-Answers.md
        09__Blueprint-Critique-Reply-Round-2.md
        100__Election-Sim.cpp
        100__Election-Sim.exe
        10__Blueprint-Critique-Reply-My-Answers-Round-2.md
        Blueprint-Misalignment-Report_v01.md
        Blueprint-Misalignment-Report_v01.md.pdf
        junk.md
        zz__Links-Resources.md
```

BLUEPRINT UPDATE PROMPT:

# Task: Produce Revised Algorithmic Blueprint (`12__Blueprint__v2.md`)

Using the existing `Blueprint__v1` file located in the folder tree above as your baseline, create a new, revised algorithmic blueprint file named `12__Blueprint__v2.md` in the same directory/structure convention as `Blueprint__v1`.

## Strict Output & Scope Constraints
1. **Only create `12__Blueprint__v2.md`.** Do **not** edit `Blueprint__v1`, C++ source/header files, or any other file in the repository at this point.
2. **Do not generate C++ implementation code** inside `12__Blueprint__v2.md` (no full C++ class/function definitions or implementation code blocks). Describe all structures, contracts, data types, and pseudocode at the algorithmic blueprint level.
3. **Course Scope (CIS-251 Intro C++ Capstone):** Keep all architectural choices practical and grounded in intro C++ topics: functions, references (`&` / `const &`), arrays/vectors (`std::vector`), strings (`std::string`), classes (`class` and scoped `enum class`), file streams (`ifstream` / `ofstream`), basic algorithms, plus the explicitly mandated centralized message dictionary, `security_log.txt` logging, and exception-based diagnostic handling for `admin`. Do not overcomplicate the design.
4. **Do not include or rewrite a Requirements-to-Tests Traceability Table** in `12__Blueprint__v2.md` at this time (any traceability table updates are explicitly deferred to a later pass).
5. **Preserve existing document framing:** Keep the existing CSS link, site logo, navigation breadcrumbs, metadata header block (updating the title/version to `Algorithmic Blueprint v2` and updating the blueprint date if appropriate), and overall Markdown style/sections from `Blueprint__v1`.
6. **Preserve every detail below with zero compression or omission.**

---

## 1. Problem Statement Revisions
- Remove the leftover template note from v1 (`"The project files do not identify a specific real-world organization or explain its current voting process; the student should add that context in their own words."`). Replace it only with a concise note if real-world organizational context remains optional/student-supplied, without leaving instructional meta-text behind.
- Update the Problem Statement to reflect all v2 capabilities:
  - Console election where voters choose between `"Elves"` and `"Dwarves"`.
  - Configurable input trimming (`trim()`), strict name character/length validation, and `MAX_TRIES` retry loops for voter input.
  - Prime Directive single-load caching of `votes_recorded.txt` into an in-memory `vector<User>`.
  - Sequential `ID` tracking, case-insensitive duplicate vote prevention, newline-safe/verified vote appending, and tie-breaking winner declaration.
  - Security incident logging to `security_log.txt`, centralized `SystemMessage` dictionary error handling (`100`-series regular voter messages vs. `500`-series `admin` exception diagnostics), and read-only `admin` file inspection mode.

---

## 2. Core Architectural Principles & Conventions

### A. Prime Directive (Single-Load Caching)
- Load and validate `votes_recorded.txt` **as few times as possible** (once per run during normal operation).
- Load valid records once into an in-memory `vector<User>` (`users`) and use that cached collection as the single data source for:
  - Duplicate checking (`hasVoted`)
  - Vote counting (`users.size()`)
  - Winner calculation (`declareWinner`)
- Do **not** perform redundant file reads (retire `getTotalVotes()` as a separate file-reading pass; rely on the cached `users` vector instead).
- Only modify/sync data after an actual file change: when `recordVote()` succeeds, append `currentUser` to the cached `users` vector in memory (or re-read strictly after a write change).

### B. Type & Naming Conventions
- **Standardize on `class` and `enum class`:** Use `class` (NOT plain `struct`) for all custom structured entities (`User`, `SystemMessage`) to enforce encapsulation, and use scoped **`enum class`** (e.g., `MessageAudience`) to prevent constant-name collisions. (Document briefly in a design note that `struct class` is not a valid C++ keyword pair, `struct` and `class` share type-scope rules while `class` defaults to `private`, and `enum class` prevents naming collisions across constants.)
- **Naming style (Standard C++ `PascalCase` / `camelCase`):** Use `PascalCase` for `class` and `enum class` type names (`User`, `SystemMessage`, `MessageAudience`) and `camelCase` with descriptive nouns for variables, parameters, and strings (`firstName`, `lastName`, `fullName`, `errorTable`, `currentUser`) rather than Hungarian type prefixes like `strFruits`.

### C. Centralized Message & Error Dictionary (`SystemMessage`)
- **No one-off hardcoded error strings:** All user-facing and admin-facing error/status messages must live in a single centralized dictionary collection (e.g., `vector<SystemMessage>`) so messages are reusable and editable in one location.
- **`SystemMessage` class attributes:**
  - `code` (`int`)
  - `audience` (`MessageAudience` scoped `enum class`: `Voter`, `Admin`)
  - `message` (`string`)
- **Code Numbering Convention (Avoid C++ Octal Gotcha):**
  - Store codes as standard decimal `int` values:
    - **`100`–`199` (`100`-series)** for regular voter messages (vague, polite, non-technical).
    - **`500`–`599` (`500`-series)** for `admin` exception/diagnostic messages (e.g., `Malformed File Exception [502]: <Error description>`).
  - Explicitly document why `100`-series is used instead of `000`-prefixed integer literals: in C++, integer literals beginning with `0` (e.g., `000`, `001`, `008`, `009`) are parsed as **octal (base-8)**, causing `008` and `009` to fail compilation.

---

## 3. Global Constants & Updated Data Dictionary

Include and accurately document all of the following constants and variables (including type, valid range/values, purpose, and persistence):

| Name | Type | Valid Range / Values | Purpose | Persistent? |
|---|---|---|---|---|
| `MIN_NAME_PART_LENGTH` | `const int` | `2` | Minimum length for trimmed `firstName` and `lastName` | No |
| `MAX_FIRST_NAME_LENGTH` | `const int` | `20` | Maximum length for trimmed `firstName` | No |
| `MAX_LAST_NAME_LENGTH` | `const int` | `40` | Maximum length for trimmed `lastName` | No |
| `MAX_FULL_NAME_LENGTH` | `const int` | `60` | Maximum length for `fullName` (`firstName + " " + lastName`) | No |
| `VOTER_BASE_TOTAL` | `const int` | `4` | Exact vote total at which election closes and winner check occurs | No |
| `MAX_TRIES` | `const int` | Positive integer (configured retry cap) | Maximum input attempts for name parts and ballot entry | No |
| `votesRecordFilename` | `const string` | `"votes_recorded.txt"` | Fixed filename for persisted vote records | Fixed constant |
| `SECURITY_LOG_FILENAME` | `const string` | `"security_log.txt"` | Fixed filename for security/integrity incident logging | Fixed constant |
| `id` (`ID`) | `unsigned int` | `0` (unsaved in memory); `1` to `2 * VOTER_BASE_TOTAL` (`1–8`) persisted | Sequential auto-increment-style record number preserving exact insertion order | Yes, in vote record |
| `firstName` | `string` | Trimmed (`" \t"`); `2–20` chars; `A–Z`, `a–z`, `-` only (no spaces, no `\|`) | Collect and validate voter first name (or `"admin"` trigger) | No |
| `lastName` | `string` | Trimmed (`" \t"`); `2–40` chars; `A–Z`, `a–z`, `-` only (no spaces, no `\|`) | Collect and validate voter last name | No |
| `fullName` | `string` | Valid `firstName` + `" "` + `lastName`; max `60` chars | Voter identity and case-insensitive duplicate checking | Yes, in vote record |
| `party` | `string` | `""` pre-vote; strictly `"Elves"` or `"Dwarves"` after valid vote | Stores voter's selected party | Yes, in vote record |
| `alreadyVoted` | `bool` | `false` pre-vote; `true` after `castVote()` or file load | Enforces `User` lifecycle state transitions | Derived on load |
| `voteEpoch` | `long` | `0` before vote; non-negative Unix timestamp after vote | Supplies chronological time-order for tie-breaking | Yes, in vote record |
| `dateVotedStr` | `string` | `""` before vote; non-empty formatted date string (no `\|`) after vote | Human-readable vote date | Yes, in vote record |
| `timeVotedStr` | `string` | `""` before vote; non-empty formatted time string (no `\|`) after vote | Human-readable vote time | Yes, in vote record |
| `users` | `vector<User>` | `0` to `VOTER_BASE_TOTAL` valid `User` records during normal operation | Single-load in-memory cache for duplicate checks, count, and winner tally | No; cached from file |
| `systemMessages` | `vector<SystemMessage>` | Centralized `100`-series (Voter) and `500`-series (Admin) entries | Single-source-of-truth message/error lookup table | No |

Preserve the pipe-delimited record format specification: `ID|date|time|epoch|name|party`, and remove the obsolete v1 `//TODO: policy for malformed lines, duplicate IDs/names, and | characters in fields` now that those policies are fully defined below.

---

## 4. Updated Business Rules & Policies (Replace/Expand R1–R7 and Add New Rules)

Ensure the Rules & Decisions table and accompanying policy notes capture every one of these exact behaviors:

1. **R1 — Name Trimming, Character Restrictions, Length Limits & Retries:**
   - Prompt for `firstName` and `lastName` separately (unless `"admin"` is entered at the `firstName` prompt—see Admin rule).
   - Apply a reusable configurable `trim(text, charsToTrim)` helper (stripping `" \t"`) before validating each input.
   - Restrict allowed characters in `firstName` and `lastName` strictly to uppercase letters (`A–Z`), lowercase letters (`a–z`), and hyphen (`-`). Exclude internal spaces, `|`, digits, and all other punctuation or control characters.
   - Length rules:
     - `firstName`: `MIN_NAME_PART_LENGTH` (`2`) to `MAX_FIRST_NAME_LENGTH` (`20`) characters.
     - `lastName`: `MIN_NAME_PART_LENGTH` (`2`) to `MAX_LAST_NAME_LENGTH` (`40`) characters.
     - `fullName` (`firstName + " " + lastName`): maximum `MAX_FULL_NAME_LENGTH` (`60`) characters; longer full names produce a dictionary message such as `"Sorry, but names can only be max 60 characters long."`
   - Implement a `MAX_TRIES` retry loop for invalid `firstName` and `lastName` entries; exit cleanly if `MAX_TRIES` is exhausted.

2. **R2 — Duplicate Voting Policy (Interactive vs. Stored File Integrity):**
   - Duplicate matching on `fullName` against the cached `users` vector is **case-insensitive** (`hasVoted`).
   - **Interactive duplicate on a healthy file:** Block the voter before the ballot, display a polite `100`-series dictionary message, and stop cleanly without writing to `votes_recorded.txt`.
   - **Duplicate names already present inside `votes_recorded.txt` on load:** Treat as a file-integrity/tampering error; log to `security_log.txt`, trigger exception/role-based error handling (vague `100`-series message for regular voters; detailed `500`-series exception + read-only file dump for `admin`), and stop.

3. **R3 — Ballot Input, Trimming & Retries:**
   - Apply `trim(choice, " \t")` before validating ballot input.
   - After trimming, input must be strictly 1 character: `'A'`/`'a'` selects `"Elves"`; `'B'`/`'b'` selects `"Dwarves"`. Any other value, empty input, or multi-character string is invalid.
   - Implement a `MAX_TRIES` retry loop for invalid ballot choices; stop cleanly if `MAX_TRIES` is exhausted.

4. **R4 — Guaranteed Write, Newline Safety & Write Verification:**
   - A vote is counted **only** if `recordVote()` succeeds.
   - **Newline-safe append:** Before appending to an existing non-empty `votes_recorded.txt`, inspect whether the file already ends with `'\n'`; if not, write a leading `'\n'` first so a new record can never concatenate onto the previous line. Always terminate every written record with `'\n'`.
   - **Stream verification:** Check stream state (`!outFile.fail()` / `outFile.good()`) **after** writing AND **after** `flush()` and `close()`. On write failure, display the dictionary error message, do **not** add `currentUser` to `users`, do **not** count the vote, and do **not** run `declareWinner()`.
   - On write success, append `currentUser` to the cached `users` vector in memory (maintaining Prime Directive caching).

5. **R5 — Election Threshold (`VOTER_BASE_TOTAL = 4`) & Overflow Policy:**
   - **Startup / Post-Load Count Checks (before presenting ballot):**
     - If valid vote count `>= VOTER_BASE_TOTAL + 1` (e.g., `>= 5`): log `"total votes recorded exceeds voter base"` to `security_log.txt`, display the `100`-series irregularities/closed message to regular voters (e.g., `"Sorry, we found irregularities with the vote record. Voting is closed while we sort this out. Please try again later."`) or `500`-series diagnostic to `admin`, and stop without accepting a vote.
     - If valid vote count `== VOTER_BASE_TOTAL` (`4`): display `"the election has ended"`-style dictionary message and run/display election results (`declareWinner(users)`). Do **not** log this normal closed state to `security_log.txt`. Stop without accepting another vote.
   - **Post-Vote Winner Check (when election was open `< 4` and new vote succeeded):**
     - If `users.size() == VOTER_BASE_TOTAL` (`4`): end the election, run tie/majority check (`declareWinner(users)`), and output election results.
     - Otherwise (`< 4`): election remains open.
     - In either case, thank the user for voting and close the program.
   - Fix the v1 Compact Algorithm indentation bug so `OTHERWISE, the party with the most votes wins` is nested strictly **inside** the `count == VOTER_BASE_TOTAL` branch.

6. **R6 — File State, Cross-Platform Line Trimming & Strict Malformed-Record Policy:**
   - **Missing or 0-byte empty file:** Both represent a valid empty first run (`0` votes, empty `users` vector).
   - **Unreadable or malformed file:** Treated as an error; logged to `security_log.txt`; handled via exception/status table (`500`-series details + read-only file dump for `admin`; vague `100`-series message for regular voters).
   - **Line-level whitespace policy:** Strip trailing `'\r'` (via `trim(line, "\r")`) when reading lines so Windows `\r\n` endings do not corrupt the `party` field. Normal trailing `'\n'` at EOF terminates `getline()` cleanly; any unexpected blank or whitespace-only line inside the file is malformed.
   - **Strict Malformed-Record Criteria (`ID|date|time|epoch|name|party`):**
     1. Exact delimiter count: exactly **5** `|` characters (**6** non-empty fields; no missing or extra fields).
     2. `ID`: digits only, valid `unsigned int` in range `1` to `2 * VOTER_BASE_TOTAL` (`1–8`) for persisted records (`0` reserved for unsaved in-memory `User`).
     3. `date` and `time`: non-empty strings containing no `|`.
     4. `epoch`: digits only, valid non-negative `long`.
     5. `name`: valid `fullName` (`firstName` 2–20 + `" "` + `lastName` 2–40, total `<= 60`, only `A–Z`/`a–z`/`-`), and **no duplicate `fullName`** already seen in the file.
     6. `party`: **strict exact-case match** to `"Elves"` or `"Dwarves"` only. Because only the program writes `votes_recorded.txt`, any other casing (e.g., `"ELVES"`, `"elves"`, `"eLves"`, `"eLVEs"`, `"dwarves"`) or unknown party string is treated as suspected manual tampering, flagged as malformed, and logged to `security_log.txt`.

7. **R7 — Tie-Breaking Policy & Boundary Guard:**
   - **Streamlined rule statement:** *"If tied, the party of the second-to-last voter wins—among the final two votes, the earlier ballot breaks the tie (using `ID` if epochs match)."*
   - Since `votes_recorded.txt` is strictly sequential append-only (no random-access insertions, no deletions), `ID` represents true insertion order to break equal-second timestamps deterministically.
   - Include a defensive boundary guard (`users.size() >= 2`) before indexing the second-to-last voter so even if `VOTER_BASE_TOTAL` is temporarily altered during testing, out-of-bounds access cannot happen.

8. **R8 (New Rule) — `admin` Read-Only Mode & Role-Based Error Handling:**
   - Entering `"admin"` (after `trim()`) at the `firstName` prompt activates **read-only `admin` diagnostic mode** immediately: skips `lastName`, skips ballot/voting, never consumes a voter slot, and never alters `votes_recorded.txt`.
   - On file load/integrity/overflow errors:
     - Log incident to `security_log.txt`.
     - If `admin`: throw/catch an exception and display the `500`-series message (`Malformed File Exception [<code_int>]: <Error description>`) plus read-only contents of `votes_recorded.txt`.
     - If regular voter: display only the vague `100`-series dictionary message without exposing file details or technical errors.
   - If the file is valid (or missing/empty) and user is `admin`: display read-only contents/summary of `votes_recorded.txt` and exit cleanly.

9. **R9 (New Rule) — Input Stream `EOF` Handling:**
   - If `readLine()` encounters `EOF` during `firstName`, `lastName`, or ballot entry, exit cleanly without recording a partial vote, using the centralized `SystemMessage` dictionary (`100`-series `"Sorry, the program ended unexpectedly. Please restart and try again."` for regular voters; `500`-series context identifying the input stage for `admin`).

---

## 5. Class & Function Responsibilities Updates

Update the Class and Function Responsibilities section to define:

- **`User` (`class`):**
  - Attributes: `id` (`unsigned int`), `fullName` (`string`), `party` (`string`), `alreadyVoted` (`bool`), `voteEpoch` (`long`), `dateVotedStr` (`string`), `timeVotedStr` (`string`).
  - **Pre-vote default invariant (newly constructed `User`):** `id = 0`, `alreadyVoted = false`, `party = ""`, `voteEpoch = 0`, `dateVotedStr = ""`, `timeVotedStr = ""`.
  - **Post-vote invariant:** `alreadyVoted = true`, `party` is `"Elves"` or `"Dwarves"`, `voteEpoch > 0`, `dateVotedStr` and `timeVotedStr` set; `id` assigned (`1` to `2 * VOTER_BASE_TOTAL`) when persisted.
  - **Loader constructor:** Dedicated constructor (or reconstruction helper) accepting persisted `(id, date, time, epoch, fullName, party)` from `votes_recorded.txt` with `alreadyVoted = true`, so historical timestamps are never overwritten by `castVote()`.
  - **`castVote(char choice)`:** Rejects if `alreadyVoted` is already `true` (prevents double-casting inside retry loops); otherwise validates `A`/`a` or `B`/`b` and sets `party`, `alreadyVoted = true`, `voteEpoch`, `dateVotedStr`, and `timeVotedStr`.
  - **`recordVote(const string& filename, unsigned int nextId)`:** Precondition guard rejects if `alreadyVoted` is `false`; sets `id = nextId`; ensures newline-safe appending on existing non-empty files; appends `ID|date|time|epoch|name|party\n`; verifies stream state after `flush()` and `close()`.
- **`SystemMessage` (`class`) & `MessageAudience` (`enum class`):**
  - Encapsulates `int code`, `MessageAudience audience` (`Voter`, `Admin`), and `string message`.
  - Paired with a central `vector<SystemMessage>` dictionary builder and lookup helper `getSystemMessage(const vector<SystemMessage>& table, int code)` (or role-aware message retrieval).
- **Updated Free / Helper Functions (with explicit reference semantics):**
  - `trim(const string& text, const string& charsToTrim = " \t")`: Returns trimmed string using `find_first_not_of` / `find_last_not_of` and `substr` (handling all-whitespace strings safely).
  - `readLine(const string& prompt, string& text)`: Displays prompt, reads line via `getline`, passes result by `string&`, returns `false` on `EOF`.
  - `isValidNamePart(const string& part, int minLen, int maxLen)` and `isValidFullName(const string& first, const string& last)`: Enforces `A–Z`, `a–z`, `-`, length bounds (`2–20`, `2–40`, total `<= 60`).
  - `isMalformedFile(const string& filename, const vector<SystemMessage>& messages, int& outErrorCode, string& outAdminDetail)` (or integrated with `loadVoteRecordsFile`): Validates missing/0-byte empty vs. unreadable vs. malformed records (5 `|` delimiters, `ID`, `date`/`time`, `epoch`, valid name, no in-file duplicate names, strict exact-case `party`) and throws/reports `500`-series diagnostics for `admin` / `100`-series for voters.
  - `loadVoteRecordsFile(const string& filename, vector<User>& users, ...)`: Replaces `loadUsers`. Passes `filename` by `const string&` and `users` by `vector<User>&`. Loads and validates `votes_recorded.txt` once into `users`; treats missing or 0-byte file as valid empty (`0` records); throws/signals error on unreadable, malformed, duplicate-in-file, or `>= VOTER_BASE_TOTAL + 1` overflow.
  - `logSecurityEvent(const string& logFilename, const string& details)`: Appends timestamped security event details to `SECURITY_LOG_FILENAME` (`"security_log.txt"`).
  - `hasVoted(const vector<User>& users, const string& fullName)`: Searches cached `users` via `const` references for a case-insensitive `fullName` match.
  - `declareWinner(const vector<User>& users)`: Operates strictly on cached `const vector<User>& users` (no disk re-read); tallies `"Elves"` vs. `"Dwarves"`; applies majority rule or second-to-last tie-breaker (by `voteEpoch`, breaking ties by `id`, guarded by `users.size() >= 2`).
  - `displayAdminFileView(const string& filename)`: Displays read-only contents of `votes_recorded.txt` for `admin`.
  - Retire `getTotalVotes()` as a separate file-reading function (note its retirement explicitly in the unit table or transition note so no ambiguity remains).

---

## 6. Revised Compact Algorithm

Rewrite the Compact Algorithm pseudocode to match this exact execution sequence:

1. `INITIALIZE` centralized `systemMessages` dictionary (`100`-series voter messages and `500`-series `admin` diagnostic messages).
2. `DISPLAY` welcome message.
3. `PROMPT & READ` `firstName` in a loop up to `MAX_TRIES` attempts:
   - If `readLine` hits `EOF`, look up dictionary EOF message (`100`-series), display, and exit cleanly.
   - `TRIM` `" \t"` from `firstName`.
   - **Admin shortcut check:** If `firstName == "admin"`, set `isAdmin = true` and exit name-input loop immediately (skip `lastName` and ballot).
   - Validate `firstName` (`2–20` chars, `A–Z`/`a–z`/`-` only); if invalid and tries remain, display validation dictionary message and retry; if `MAX_TRIES` exhausted, display failure dictionary message and exit.
4. If NOT `isAdmin`:
   - `PROMPT & READ` `lastName` in a loop up to `MAX_TRIES` attempts (handle `EOF` cleanly; `TRIM` `" \t"`; validate `2–40` chars, `A–Z`/`a–z`/`-` only; retry up to `MAX_TRIES` or exit).
   - `JOIN` `fullName = firstName + " " + lastName`; validate `fullName.length() <= MAX_FULL_NAME_LENGTH` (`60`); if exceeded, display `fullName` max-length dictionary message (`100`-series) and exit.
   - `CREATE` `currentUser(fullName)` (pre-vote invariant: `id = 0`, `alreadyVoted = false`, empty `party`/`date`/`time`, `voteEpoch = 0`).
5. **Single-Pass Load & Integrity Check (Prime Directive):**
   - `TRY` calling `loadVoteRecordsFile(votesRecordFilename, users)` (which handles missing/0-byte = empty `users`, runs `isMalformedFile` strict validation + in-file duplicate check, and checks `users.size() >= VOTER_BASE_TOTAL + 1` overflow).
   - `IF` load fails (unreadable, malformed, duplicate-in-file, or overflow):
     - `CALL` `logSecurityEvent(SECURITY_LOG_FILENAME, detailedReason)` (e.g., `"total votes recorded exceeds voter base"`, suspect `party` casing, malformed record, etc.).
     - `IF isAdmin`: catch/display `500`-series `Malformed File Exception [code]: description` AND call `displayAdminFileView(votesRecordFilename)` (read-only).
     - `ELSE`: display vague `100`-series dictionary message (without technical details).
     - `STOP` program.
6. `IF isAdmin` (and file is healthy or empty):
   - `CALL` `displayAdminFileView(votesRecordFilename)` (read-only summary/contents).
   - `DISPLAY` closing message and `EXIT` without voting.
7. **Closed-Election Check (`== VOTER_BASE_TOTAL`):**
   - `IF users.size() == VOTER_BASE_TOTAL`:
     - `DISPLAY` `"the election has ended"`-type dictionary message (do **not** log to `security_log.txt`).
     - `CALL` `declareWinner(users)` and display election results.
     - `DISPLAY` thank-you / closing message and `EXIT`.
8. **Duplicate Voter Check:**
   - `IF hasVoted(users, fullName)` is `true`:
     - `DISPLAY` duplicate-voter dictionary message (`100`-series) and `EXIT`.
9. **Ballot Input (`MAX_TRIES` Loop):**
   - `DISPLAY` A/B ballot (`A`/`a` = Elves, `B`/`b` = Dwarves).
   - `LOOP` up to `MAX_TRIES`:
     - Read ballot input via `readLine`; if `EOF`, display `100`-series EOF dictionary message and `EXIT`.
     - `TRIM` `" \t"` from input.
     - Check input length `== 1` and `currentUser.castVote(choice[0])` succeeds; if valid, break loop; otherwise display invalid-ballot dictionary message and retry.
   - If `MAX_TRIES` exhausted without valid vote, display failure dictionary message and `EXIT`.
10. **Persist Vote & Sync Cache:**
    - Compute `nextId = users.size() + 1`.
    - `IF` `!currentUser.recordVote(votesRecordFilename, nextId)` (including newline-safe check and post-`flush()`/`close()` verification):
      - `DISPLAY` write-error dictionary message (`100`-series), do **not** add to `users`, do **not** count vote, and `EXIT`.
    - `APPEND` `currentUser` to cached `users` vector in memory.
11. **Winner Check & Program Close (Fixed Branch Nesting):**
    - `IF users.size() == VOTER_BASE_TOTAL`:
      - End election.
      - `IF` Elves count `==` Dwarves count:
        - Guard `users.size() >= 2`; second-to-last voter's party wins (earliest of final two by `voteEpoch`, breaking equal-epoch ties by `id`).
      - `OTHERWISE`:
        - Party with the most votes wins.
      - `DECLARE WINNER & OUTPUT ELECTION RESULTS`.
    - `OTHERWISE`:
      - Election remains open (no winner declared).
    - `DISPLAY` thank-you-for-voting and closing message.
    - `END`.