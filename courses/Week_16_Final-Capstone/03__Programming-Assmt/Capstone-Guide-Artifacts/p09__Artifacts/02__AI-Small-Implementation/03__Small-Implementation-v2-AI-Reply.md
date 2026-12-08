<!-- Custom stylesheet -->
<link rel="stylesheet" href="../../_css/main.css">

<!-- Site logo -->
![Site Logo](/_pix/logos/logo-ehw-kb-h32.png)

> [🏚️ README](../../../README.md) | [📁 Courses](../../index.md) | [📚 Vocabulary](../../Vocabulary.md) | [🗓️ Assignments Schedule](../Assignments_Schedule.md) | [🔖 Bookmark](#bookmark)

# 🗳️ Generate a small C++ implementation (v2): Gemini's Reply 1

> --- --- ---
> - **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
> - **Assignment:** Week 16 — Capstone: The Object-Oriented Logic & Architecture Challenge
> - **Program:** FINAL-CAPSTONE: Simple Election Simulator

> - ### **Deliverable:** Prompt Guide, p. 9 #2 — Generate a small C++ implementation

> - **Author:** Eric L. Hepperle
> - **Date Created:** 2026-12-08, 1:25pm
> --- --- ---

> This is one of many **artifacts** based on the assignment steps from page 9 of the [AI Studio Capstone Guide PDF](../../../../01__Getting-Started/CIS_251_AI_Studio_Capstone_Guide.pdf) (aka, "_The Object-Oriented Blueprint & C++ Problem Solver_")

> - Gemini's reply was a long request for clarifications.

## **#GEMINI_REPLY:**

Before I write the C++ implementation, here are the ambiguities I found in the specification along with my proposed file structure. Once you clarify these points, I will implement the code incrementally.

---

### Ambiguities & Edge Cases to Clarify

1. **SystemMessage Codes (`100–107`, `150–159`, `500–506`) & Dynamic Text**
   - The spec requires all user-facing text to come from `systemMessages` via `getSystemMessage(table, code)` with no hard-coded strings elsewhere.
   - **Questions:**
     - Do you have an exact list of which message maps to each code (`100–107`, `150–159`, `500–506`), or should I assign them cleanly across prompts, validation errors, security notices, winner announcements, and file diagnostics?
     - For prompts and dynamic outputs (e.g., winner name/tally, `MalformedFileException` details, or `admin` file headings), should `SystemMessage` templates support simple placeholder substitution (or prefix/suffix composition) inside a helper so no literal strings appear in `main()` or business functions?

2. **Admin Prompt & Read-Only vs. Logging Behavior**
   - There are two slight conflicts in the admin description:
     - *Loop and exit policy* says entering any case of `admin` at the first-name prompt **skips** the last-name prompt, whereas the final acceptance note says: *"`ADMIN` at the first-name prompt, followed by empty Last-name gives a read-only file view and exit, with no writes."* Should entering `admin` skip the last-name prompt or prompt for last name and require it to be empty?
     - The final note also says *"with no writes"*, while the file policy says malformed/overflow files log to `security_log.txt` and show `500`-series diagnostics to `admin`. If `admin` opens a corrupted or overflow `votes_recorded.txt`, should it stay **strictly read-only** (display `500`-series diagnostic + raw contents without writing to `security_log.txt`), or should it still log the incident?
     - The table lists `displayAdminFileView(filename)`, while the loop policy says admin views both `votes_recorded.txt` and `security_log.txt`. Should `displayAdminFileView` accept both filenames (e.g., `displayAdminFileView(votesFilename, logFilename)`)?

3. **Retry Policy & Validation Details for Names**
   - Is `MAX_TRIES` (`3`) tracked **separately** for `firstName` (3 tries) and `lastName` (3 tries), or **combined** (3 total failed attempts across both)?
   - Because `MAX_FIRST_NAME_LENGTH` (`20`) + `" "` + `MAX_LAST_NAME_LENGTH` (`40`) = `61 > MAX_FULL_NAME_LENGTH` (`60`), if `firstName` and `lastName` are each valid on their own but `fullName` exceeds 60 chars, should that count as a `lastName` retry?
   - Are leading, trailing, or consecutive hyphens (e.g., `"-Jane"`, `"Ann--Marie"`, `"--"`) allowed by `isValidNamePart`, or only internal single hyphens?

4. **`votes_recorded.txt` ID Rules (`1–8` vs. `VOTER_BASE_TOTAL = 4`)**
   - The data dictionary lists `id` valid range as `1` to `2 * VOTER_BASE_TOTAL` (`1–8`), while Rule 5 sets `VOTER_BASE_TOTAL = 4` and rejects 5+ records as `VOTER_BASE_OVERFLOW` (`505`).
   - Should `loadVoteRecordsFile` enforce that `ID`s are strictly sequential (`1, 2, 3, ...`) or simply positive integers (`1 <= id <= 2 * VOTER_BASE_TOTAL`) in strictly increasing order, while enforcing record count `<= VOTER_BASE_TOTAL` (`4`)?

5. **`MalformedFileException` Code Mapping (`501–505`) & `500` / `506`**
   - Please confirm the intended mapping for `500–506`. For example:
     - `500`: General / unreadable file error (or admin view header)
     - `501`: Blank line or wrong field count (`!= 6`)
     - `502`: Non-numeric or out-of-range `ID` / `voteEpoch` (or empty fields)
     - `503`: `DUPLICATE_IN_FILE`
     - `504`: `SUSPECT_PARTY_CASING` / invalid `party`
     - `505`: `VOTER_BASE_OVERFLOW` (> 4 records)
     - `506`: Unreadable `security_log.txt` or log write failure diagnostic

6. **Target Compiler, OS, and Timezone (`T`) Formatting**
   - What C++ standard and compiler/OS are you using (e.g., `g++` on Linux/macOS, MinGW/MSVC on Windows, C++17)?
   - Note that in standard `<ctime>` (`std::strftime`), `%Z` produces short abbreviations like `CST` on POSIX/macOS, whereas Windows MSVC/MinGW often outputs full names like `"Central Standard Time"`. Do you want standard `strftime("%Z")` directly, or a small helper to abbreviate Windows multi-word timezone strings if needed?

---

### Proposed File Structure

To keep the code modular using standard, course-covered C++ concepts (private state, constructors, `const` references, `std::vector`, `<fstream>`, `<stdexcept>`, `<ctime>`):

1. **`Constants.h`**
   - All fixed spec constants (`MIN_NAME_PART_LENGTH`, `MAX_FIRST_NAME_LENGTH`, `MAX_LAST_NAME_LENGTH`, `MAX_FULL_NAME_LENGTH`, `VOTER_BASE_TOTAL`, `MAX_TRIES`, `VOTES_RECORD_FILENAME`, `SECURITY_LOG_FILENAME`).
2. **`SystemMessage.h` / `SystemMessage.cpp`**
   - `MessageAudience` (`enum class`: `Voter`, `Admin`), `SystemMessage` class, `MalformedFileException` class (inheriting `std::runtime_error`), `buildSystemMessages()`, and `getSystemMessage(const std::vector<SystemMessage>& table, int code)`.
3. **`User.h` / `User.cpp`**
   - `User` class with private state (`id`, `fullName`, `party`, `alreadyVoted`, `voteEpoch`, `dateVotedStr`, `timeVotedStr`), pre-vote and historical-loader constructors, `castVote(char choice)`, `recordVote(const std::string& filename, unsigned int nextId)`, and static `formatTimestamp(long epoch, std::string& outDate, std::string& outTime)`.
4. **`ElectionUtils.h` / `ElectionUtils.cpp`**
   - String/input helpers: `trim`, `toLowerStr`, `readLine`, `isValidNamePart`, `isValidFullName`.
   - File, security, and tally logic: `isMalformedFile`, `loadVoteRecordsFile`, `logSecurityEvent`, `hasVoted`, `declareWinner`, `displayAdminFileView`.
5. **`main.cpp`**
   - Single-run election orchestration: welcome message, name/admin input loops, single-pass file load, closed-election check, duplicate check + security logging, ballot input loop, verified write + cache append, and winner check.

---

Please let me know your preferences on the questions above (and whether you prefer the multi-file structure above or a single `.cpp` file), and I will begin the incremental implementation.