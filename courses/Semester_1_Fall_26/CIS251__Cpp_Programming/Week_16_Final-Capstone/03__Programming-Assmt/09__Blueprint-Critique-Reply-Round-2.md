<!-- Custom stylesheet -->
<link rel="stylesheet" href="../../_css/main.css">

<!-- Site logo -->
![Site Logo](/_pix/logos/logo-ehw-kb-h32.png)

> [🏚️ README](../../../README.md) | [📁 Courses](../../index.md) | [📚 Vocabulary](../../Vocabulary.md) | [🗓️ Assignments Schedule](../Assignments_Schedule.md) | [🔖 Bookmark](#bookmark)

# 🧐 Blueprint Critique Reply — Round 2: Google AI Studio

> --- --- ---
> - **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
> - **Assignment:** Week 16 — Capstone: The Object-Oriented Logic & Architecture Challenge
> - **Author:** Eric L. Hepperle
> - **Program:** FINAL-CAPSTONE: Simple Election Simulator
> - **AI Assistant:** Google AI Studio
> - **Blueprint Critique date:** 2026-12-07, 6:27 am
> --- --- ---

> Below is the reply from Gemini to the **[My Answers](./08__Blueprint-Critique-Reply-My-Answers.md)** doc.  

Continuing from the initial update plan, here is a deeper pass covering the remaining design interactions, specific C++ gotchas in your decisions, and the concrete section-by-section blueprint changes proposed for your approval. *(No files have been changed, no C++ code is generated, the Traceability Table remains untouched, and no new questions are asked.)*

---

## 1. Remaining Clarifications, Alternatives & Case Studies

### A. Streamlining the R7 Tie-Breaker Explanation (Item 4.01)
- **Option A — Concise rationale (Recommended):** *"If tied, the party of the second-to-last voter wins—among the final two votes, the earlier ballot breaks the tie (using `ID` if epochs match)."*
  - *Pros:* Clear, professional, removes informal phrasing while preserving your "early bird" reasoning.
  - *Cons:* Slightly longer than a pure rule statement.
- **Option B — Rule-only phrasing:** *"If tied, the party of the second-to-last voter by epoch wins (using `ID` insertion order if epochs match)."*
  - *Pros:* Shortest and easiest to verify against test cases.
  - *Cons:* Omits the "why" behind choosing second-to-last over last.

### B. `ID` Persistence & Bounds Alignment (Item 6.01)
- **Clarification of `ID` behavior:**
  - In memory before a vote is saved, a `User` object starts with `ID = 0` (meaning *not yet persisted*). Once `recordVote()` appends the vote, the persisted `ID` is assigned sequentially starting at `1` (`users.size() + 1` or `lastID + 1`).
  - Why `0` to `2 * VOTER_BASE_TOTAL` (`0–8`) matters alongside `4.02`: Normal valid elections only assign `ID` values `1` through `4`. Allowing the parser's numeric sanity range up to `2 * VOTER_BASE_TOTAL` lets `loadVoteRecordsFile()` distinguish a **physically valid record** that overflows the election count (`ID = 5`, handled by your `>= VOTER_BASE_TOTAL + 1` rule and logged to `security_log.txt`) from a **corrupted/garbage ID** (like `-1`, `"abc"`, or `9999`).

### C. Error Code Numbering & the C++ `000` Octal Gotcha (Item 9.02)
- **Important C++ constraint:** In C++, any integer literal with a leading zero (such as `000`, `001`, `007`) is treated as **octal (base-8)**, which means `008` and `009` cause a compile error!
- **Option A — `100`-series for normal voters, `500`-series for `admin` (Recommended):** Store error codes as standard `int` values (`100–199` for regular voter messages, `500–599` for `admin` diagnostics).
  - *Pros:* Zero octal compile traps; clean separation of ranges; natural sorting and comparisons.
  - *Cons:* Codes start at `100` instead of `000`.
- **Option B — `1–99` (normal) and `500–599` (admin) stored as plain `int`, zero-padded only when displayed:** Store `1, 2, 3...` in `int` and format to 3 digits (`001`, `008`) only in output/log text.
  - *Pros:* Preserves `"001"`–style display formatting without octal compiler errors.
  - *Cons:* Requires formatting logic every time a code is printed.
- **Case Studies:**
  - *Case Study 1 (Malformed file for normal voter):* Voter `"Jane Doe"` hits a damaged record -> program looks up code `102` (or `002` formatted) and prints: `"Sorry, we found irregularities with the vote record. Voting is closed while we sort this out. Please try again later."`
  - *Case Study 2 (Malformed file for `admin`):* User `"admin"` hits the same damaged record -> program throws/catches code `502` and prints: `"Malformed File Exception [502]: Invalid party casing 'elves' on line 3."`

### D. `struct class` Naming-Collision Note (Global Preference)
- In C++, `struct class` is not a valid keyword pair; `struct` and `class` have identical type-name scoping rules (the only difference is default `public` vs. `private` member access). What *does* prevent constant-name collisions in C++ is **`enum class`** (scoped enumerations), while **`class`** enforces private encapsulation.
- To honor your intent cleanly: the update plan standardizes all record/entity definitions (`User`, `SystemMessage`) as **`class`** (with `PascalCase` type names and `camelCase` variable names) and uses **`enum class`** for any named status/audience categories.

### E. Line-Level Whitespace & Blank Lines in `votes_recorded.txt` (Item 10.03)
- Standard `std::string` has no built-in `.trim()`, so a reusable helper like `trim(text, charsToTrim)` (using `find_first_not_of` / `find_last_not_of` + `substr`, or a manual `isspace` loop) handles both user input and file lines cleanly.
- **Option A — Configurable `trim()` on input (`" \t"`) + strict line check on file reads with `"\r"` stripped (Recommended):**
  - *Pros:* Prevents cross-platform Windows `\r\n` bugs on the last field (`"Elves\r"`), while still catching unexpected blank lines *inside* the file as malformed.
  - *Cons:* Requires checking for a single trailing empty line at EOF vs. mid-file blank lines.
- **Option B — Trim `" \t\r\n"` on every file line and skip all empty lines:**
  - *Pros:* Very forgiving if someone leaves extra blank lines at the bottom of `votes_recorded.txt`.
  - *Cons:* Silently hides file tampering or half-written blank lines in the middle of the file.
- **Case Studies:**
  - *Case Study 1 (Cross-platform line ending):* A grader tests `votes_recorded.txt` created on Windows and runs on Linux; stripping trailing `\r` keeps `"Elves"` valid without falsely tripping the strict-case security alert.
  - *Case Study 2 (Blank line in file middle):* Line 2 of `votes_recorded.txt` is blank between record 1 and record 2; Option A flags line 2 as malformed and logs it, rather than silently ignoring file corruption.

### F. Two Design Conflicts Resolved in the Update Plan
1. **`admin` Access vs. R1 Two-Part Name Entry (`firstName` + `" "` + `lastName`):**
   - Because R1 joins two 2+ character names with a space, a regular two-part input can never equal single-word `"admin"`.
   - **Plan resolution:** Treat `"admin"` entered at the first prompt (after trimming) as a special **read-only diagnostic trigger**—skipping `lastName`, skipping voting/ballot entry, never consuming a voter slot, and showing detailed `500`-series diagnostics plus read-only file contents. *(Alternative if you prefer two-part entry: reserve `"admin"` + `"admin"` -> `"admin admin"` as the admin identity.)*
2. **Duplicate Names *Already in File* vs. *Interactive Duplicate Attempt* (R2 + 2.01):**
   - **Already in file during load:** Indicates manual editing or file corruption -> treated as malformed/integrity failure, logged to `security_log.txt`, `000`/`100`-series message to normal voters, `500`-series exception details to `admin`.
   - **Clean file + normal voter enters an existing name:** Standard R2 duplicate block -> voter is turned away politely with a non-technical message before the ballot without corrupting the file.

---

## 2. Detailed Section-by-Section Blueprint Update Plan

Upon your approval, the blueprint will be updated as follows *(keeping the Requirements-to-Tests Traceability Table unchanged)*:

1. **Problem Statement:**
   - Replace/remove the leftover template reminder sentence and align the summary with the new security logging, `admin` read-only mode, and single-load caching behavior.

2. **Rules & Decisions (R1–R7 + New Operational Rules):**
   - **R1:** Add `trim()` before validation; restrict characters to `A–Z`, `a–z`, and `-`; enforce `MIN_NAME_PART_LENGTH = 2`, max `firstName = 20`, max `lastName = 40`, max `fullName = 60` (with dedicated dictionary error message); add `MAX_TRIES` retry loop.
   - **R2 & Admin Exception:** Keep case-insensitive duplicate checking against cached `users`. Add rule for duplicate records *inside* `votes_recorded.txt` (security log + exception/role-based error) and define `admin` read-only diagnostic/file-view privilege.
   - **R3:** Apply `trim()` before checking `A`/`a` or `B`/`b`, using `MAX_TRIES` retry loop.
   - **R4 & Prime Directive:** Specify single file load into cached `users` (`vector<User>`), no redundant re-reads for counting or winner tallying, and re-read/memory sync only after a successful `recordVote()`.
   - **R5 & Overflow Rule (`4.02`):** Add explicit startup/post-load check: if valid count `>= VOTER_BASE_TOTAL + 1`, log `"total votes recorded exceeds voter base"` to `security_log.txt` and display closed/irregularities message; if count `== VOTER_BASE_TOTAL`, display `"the election has ended"` and show results (no security log). Fix the nested `OTHERWISE` branch in the algorithm.
   - **R6 & Strict Validation:** Document missing or 0-byte empty file as `0` votes; define exact malformed-record rules (5 `|` delimiters, valid `ID`, non-empty `date`/`time`, valid `epoch`, valid name, **strict case-sensitive** `"Elves"` or `"Dwarves"` with casing mismatches logged to `security_log.txt`).
   - **R7:** Streamline tie-breaker rationale and include `ID` secondary tie-breaker + `users.size() >= 2` boundary guard.
   - **EOF Rule (`13.01`):** Document graceful exit using the centralized message dictionary (`100`-series/`000`-series for voters; `500`-series context for `admin`).

3. **Data Dictionary & New Error/Security Dictionary:**
   - Update `firstName`, `lastName`, `fullName` ranges (`2–20`, `2–40`, max `60`, letters + `-`).
   - Add `ID` (`unsigned int`, `0` unassigned / `1` to `2 * VOTER_BASE_TOTAL` persisted), `MIN_NAME_PART_LENGTH = 2`, `MAX_FIRST_NAME = 20`, `MAX_LAST_NAME = 40`, `MAX_FULL_NAME = 60`, `MAX_TRIES`, and `SECURITY_LOG_FILENAME = "security_log.txt"`.
   - Add a **System Message & Error Dictionary** design section defining the `SystemMessage` `class` (`code`, `audience`, `text`), code ranges (`100`-series or zero-padded `1–99` for regular voters; `500`-series for `admin`), and `security_log.txt` append policy.

4. **Class & Function Responsibilities:**
   - Standardize custom types as `class` (`User`, `SystemMessage`) and scoped `enum class` for categories/codes.
   - Update `User`: default pre-vote invariant (`ID = 0`, `alreadyVoted = false`, empty strings, `voteEpoch = 0`), double-`castVote()` guard, pre-`recordVote()` guard (`alreadyVoted == true`), loader constructor for restoring persisted file records, and newline-safe + `flush()`/`close()`-verified `recordVote()`.
   - Rename `loadUsers` -> `loadVoteRecordsFile(const string& filename)` returning/populating `vector<User>` and integrating `isMalformedFile(const string& filename)` + exception/error-table handling.
   - Add `trim(string, string)` helper and `logSecurityEvent(const string& filename, ...)` helper.
   - Update `declareWinner(const vector<User>& users)` to operate strictly on the cached `users` vector and retire redundant `getTotalVotes()` file re-reading.

5. **Compact Algorithm:**
   - Restructure flow in this exact sequence:
     1. Display welcome -> read/trim name with `MAX_TRIES` & `EOF` check (`admin` shortcut check before or alongside R1).
     2. Load & validate `votes_recorded.txt` **once** via `loadVoteRecordsFile` into `users` (including `isMalformedFile` and `>= VOTER_BASE_TOTAL + 1` checks).
     3. Handle errors via `SystemMessage` dictionary (`500`-series exception for `admin`, vague message for regular voters) + `security_log.txt`.
     4. If `admin` and file is healthy: display read-only records and exit.
     5. If count `== VOTER_BASE_TOTAL`: display election-ended message + results, thank user, exit.
     6. Check duplicate name in cached `users` -> prompt ballot with `MAX_TRIES` -> `castVote()` -> `recordVote()` -> append `currentUser` to cached `users` -> if `users.size() == VOTER_BASE_TOTAL`, run `declareWinner(users)` -> thank user & exit.

---

This complete update plan is ready for your review and approval before any edits are made to your blueprint.
