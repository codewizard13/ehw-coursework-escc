<!-- Custom stylesheet -->
<link rel="stylesheet" href="../../_css/main.css">

<!-- Site logo -->
![Site Logo](/_pix/logos/logo-ehw-kb-h32.png)

> [🏚️ README](../../../README.md) | [📁 Courses](../../index.md) | [📚 Vocabulary](../../Vocabulary.md) | [🗓️ Assignments Schedule](../Assignments_Schedule.md) | [🔖 Bookmark](#bookmark)

# 🗳️ Algorithmic Blueprint Final: Simple Election Simulator

> --- --- ---
> - **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
> - **Assignment:** Week 16 — Capstone: The Object-Oriented Logic & Architecture Challenge
> - **Author:** Eric L. Hepperle
> - **Program:** FINAL-CAPSTONE: Simple Election Simulator
> - **Blueprint date:** 2026-12-08, 9:30 pm
> - **Implementation source of truth:** `p09__Artifacts/03__AI-Compile-Milestone`
> - **Target Build:** Multi-file C++17 (`g++ -std=c++17 -Wall -Wextra -pedantic`)
> --- --- ---

> **Change note:** Compared with [Blueprint v1](01__Blueprint__v1.md), this version aligns the rules and workflow with the compile-milestone source: it updates name limits and retries, adds the implemented admin and file-validation/persistence behavior, and marks the tie-break as nonfunctional and unverified.

## 🎯 Problem Statement

This project models a console election in which each program run processes one voter who chooses between `"Elves"` and `"Dwarves"`. The program trims voter input, validates the names and ballot, and allows a `MAX_TRIES` (`3`) retry loop for voter name parts and ballot choices. During normal operation it loads and validates `votes_recorded.txt` once into an in-memory `vector<User>` and uses that cache for case-insensitive duplicate-vote prevention, vote counting, sequential `ID` tracking, and winner calculation. A vote is appended only after a newline-safe write is verified; the cache changes only after the save succeeds.

The election closes when the recorded vote count reaches `VOTER_BASE_TOTAL` (currently `4`). The program reports the tally and a majority winner. `ElectionUtils.cpp` contains an attempted second-to-last-voter tie-breaker, but `Main.cpp` explicitly documents the tie-break feature as nonfunctional; its result is a known, unverified issue. Timestamps use a full month name and day/year for the date and local 12-hour time with seconds and `am`/`pm`; the compile-milestone code does not add a timezone abbreviation. File-integrity errors, vote-base overflows, write failures, and interactive duplicate attempts may be logged with sequential `EID` numbers to `security_log.txt`. Errors and status messages are retrieved from a centralized `SystemMessage` table. Any-case `"admin"` at the first-name prompt enters a read-only diagnostic view of the vote and security files. The project uses the compile-milestone multi-file C++17 layout described below.

## ⚖️ Rules and Decisions

| ID | Rule | Valid example | Invalid example / outcome |
|---|---|---|---|
| R1 | Prompt for `firstName` and `lastName` separately and trim `" \t"`. The first part is 2–20 characters, the last 2–40, and joined `fullName` is at most `MAX_FULL_NAME_LENGTH` (`61`). `isValidNamePart()` uses `std::isalpha()` and permits at most one internal hyphen. Retry invalid parts up to `MAX_TRIES` (`3`); stop when exhausted. | `Jane`, `Doe`; surrounding spaces/tabs are removed before validation; `Mary-Jane` is valid. | `J`, `Mary Jane`, `O'Neil`, digits, `-Jane`, `Jane-`, or `Ann--Marie`; retry up to 3 times, then stop |
| R2 | Compare `fullName` case-insensitively against cached `users`. An interactive duplicate logs `DUPLICATE_VOTE_ATTEMPT`, displays message `105`, and stops before the ballot or vote-file write. If logging fails, display `157`. Duplicate names inside the vote file are malformed-file errors (`DUPLICATE_IN_FILE`, `503`). | `jANE dOE` is blocked and logged if `Jane Doe` is cached. | A file duplicate is an integrity error, not an interactive duplicate. |
| R3 | Trim ballot input with `trim(choice, " \t")`; exactly one character is required: `A`/`a` selects `"Elves"` and `B`/`b` selects `"Dwarves"`. Retry invalid, empty, or multi-character input up to `MAX_TRIES` (`3`); then message `150` ends the run. | `" a "` selects `"Elves"`. | `C`, empty input, or `AB`; retry up to 3 times, then stop without recording. |
| R4 | Count a vote only if `recordVote()` succeeds. Ensure a leading newline when appending to a non-empty file whose last byte is not `'\n'`; terminate each record with `'\n'`; verify stream state after writing, `flush()`, and `close()`. Add `currentVoter` to cached `users` only after verified success. On failure, log `WRITE_FAILURE`; display `156` if logging succeeds, `157` if logging also fails. | Verified append followed by in-memory cache append. | Failed write: do not count, cache, or declare a winner. |
| R5 | The closing threshold is `VOTER_BASE_TOTAL` (currently `4`). At startup, exactly that many valid records means the election is already closed: display results without a security event. After a successful vote, reaching the threshold triggers the tally/winner path. More than the threshold is rejected during loading as `VOTER_BASE_OVERFLOW` (`505`); regular voter flow logs the error and displays `155`, or `157` if logging fails. | A file with exactly `VOTER_BASE_TOTAL` records closes without prompting for a ballot. | A file with `VOTER_BASE_TOTAL + 1` records is overflow; fewer than the threshold after a successful vote leaves the election open. |
| R6 | A missing (`ENOENT`) or zero-byte vote file is a valid empty first run. Unreadable files throw code `500`; malformed records use codes `501`–`505`. Strip one trailing `'\r'` from each line; blank/whitespace-only lines are malformed. Each record must satisfy the actual six-field, ID, epoch, party, duplicate, and non-empty-field checks below. | Missing file loads zero records; CRLF line ending is normalized. | Blank line, invalid field, wrong field count, non-sequential ID, or suspect party casing stops normal voter processing. |
| R7 | On a tie, `declareWinner()` attempts to select the second-to-last voter chronologically by `(voteEpoch, ID)` and checks `users.size() >= 2`. **`Main.cpp` marks the tie-breaker as nonfunctional. Its result is unresolved and must not be reported as verified.** | The intended rule is that the earlier of the final two ballots wins the tie. | Do not claim a tie test passed based only on the expected outcome in the test table. |
| R8 | A trimmed first-name entry whose lowercase form is `"admin"` immediately calls `displayAdminFileView()`: skip last name and ballot; consume no voter slot; do not write either file. The view attempts to validate vote data, catches and displays any `MalformedFileException`, and then prints the raw vote and security files. This admin path does not log the error. | `"Admin"`, `"ADMIN"`, or `"aDmIn"` at first-name prompt displays the read-only view. | Admin mode must never cast a vote or alter `votes_recorded.txt` or `security_log.txt`. |
| R9 | If `readLine()` encounters EOF at first name, last name, or ballot, display message `158` and exit without a partial vote. Admin is detected at the first-name prompt and skips later voter prompts. | EOF is handled and the program exits cleanly. | Treating EOF as an empty name or ballot and continuing. |

### Policy Notes

These notes distinguish the behavior the project must preserve from the
compile-milestone choices that document how this particular implementation
works. “Additional” means extra detail beyond the course-wide requirements; it
does not mean the existing program may ignore the detail without updating its
blueprint and tests.

#### Required Project Behavior

These are the core behavior and integrity policies for the approved election
design.

- **Input and name validation:** Apply `trim(text, " \t")` before validating
  each entered name and ballot choice. `isValidNamePart()` uses
  `std::isalpha()` on an `unsigned char` and permits a single hyphen only when
  it is neither first nor last. This is not a strict ASCII-only `A–Z`/`a–z`
  test; alphabetic behavior follows the active C locale. Part bounds are
  `2–20` for first name and `2–40` for last name, and the joined full-name
  limit is `MAX_FULL_NAME_LENGTH` (`61`).
- **Count only saved votes:** A vote counts only after `recordVote()` verifies
  the append, flush, and close. Update the in-memory `users` cache only after
  that success; a failed write must not count as a vote.
- **Configured election closure:** Use `VOTER_BASE_TOTAL`, not a hard-coded
  current value. The compile milestone sets it to `4`. Exactly that many valid
  records is a normal closed state: display message `152` and report the
  tally/winner without logging an error. More than the threshold is
  `VOTER_BASE_OVERFLOW` (`505`).
- **File state and failure routing:** A missing or zero-byte vote file means
  zero valid records. Unreadable or malformed vote data raises
  `MalformedFileException`. In normal voter flow, try to log the error and
  display message `155`; if logging fails, display `157`.
- **Admin and EOF behavior:** The admin path displays diagnostics and raw vote
  and security files read-only and does not write an incident. `readLine()`
  returning false at a name or ballot prompt displays message `158` and exits
  without a partial vote.
- **Tie-break limitation:** `declareWinner()` contains an attempted
  second-to-last-voter selection by `(voteEpoch, ID)`, but `Main.cpp` marks
  tie-breaking nonfunctional. Treat its result as unresolved and do not claim
  it is verified.

#### Additional Implementation-Specific Details

These are precise source-alignment details, not extra features mandated by the
course guide.

##### Input, Timestamp, and Record Formats

- **Timestamp format:** `dateVotedStr` uses a full English month, day without
  a leading zero, comma and space, then a four-digit year (for example,
  `"December 8, 2026"`). `timeVotedStr` uses local 12-hour time with two-digit
  minutes and seconds and lowercase `am`/`pm` (for example,
  `"12:25:00 pm"`); no timezone abbreviation is added. `User::formatTimestamp()`
  also formats security-log times. If `std::localtime()` returns `nullptr`,
  the fallback is `"January 1, 1970"` and `"12:00:00 am"`.
- **Vote record format (`votes_recorded.txt`):** Each record is one
  pipe-delimited line in the order `ID|date|time|epoch|name|party`, with
  exactly five `|` characters, six non-empty fields, and a final `'\n'`.
- **Malformed-record checks:** `isMalformedFile()` requires IDs to be digits
  only, sequential from `1`, and no greater than `VOTER_BASE_TOTAL` (`0` is
  reserved for an unsaved in-memory `User`). Date and time must be non-empty,
  but their full formats are not validated. Epoch must contain non-negative
  digits within the `long` range. Names must be non-empty and unique
  case-insensitively; loaded name grammar and joined-name length are not
  checked. Party must exactly match `"Elves"` or `"Dwarves"`; other values,
  including casing variants, produce `SUSPECT_PARTY_CASING` (`504`).
- **Line endings and blank lines:** `loadVoteRecordsFile()` removes one
  trailing `'\r'` from each line, so Windows `\r\n` does not contaminate the
  final field. `getline()` handles a normal trailing `'\n'` at EOF. A blank
  or whitespace-only line is `BLANK_LINE` (`501`).

##### Logging, Diagnostics, and Messages

- **Security log format (`security_log.txt`):** Each event is appended as
  `EID|date|time|epoch|type|details`. `EID` is one greater than the largest
  parseable ID found in the existing log; blank lines and nonnumeric IDs are
  skipped. Produced incident types include `UNREADABLE_VOTES_FILE`,
  `BLANK_LINE`, `WRONG_FIELD_COUNT`, `EMPTY_FIELD`, `INVALID_ID`,
  `INVALID_EPOCH`, `DUPLICATE_IN_FILE`, `SUSPECT_PARTY_CASING`,
  `VOTER_BASE_OVERFLOW`, `DUPLICATE_VOTE_ATTEMPT`, and `WRITE_FAILURE`.
  The implementation does **not** sanitize `|`, `'\n'`, or `'\r'` from
  `details`.
- **Centralized message dictionary (`SystemMessage`):** Prompts, status
  lines, and errors are stored in the `vector<SystemMessage>` returned by
  `buildSystemMessages()`. Codes `100–107` cover welcome/name/ballot prompts
  and validation; `150–159` cover ballot exhaustion, recorded vote, election
  close, winner, voter-facing errors, EOF, and tally; `500–506` cover admin
  diagnostics and file errors. `getSystemMessage()` looks up by integer code
  and throws `std::out_of_range` if a code is missing.

##### Implementation Structure and File-Safety Choices

- **Append safety:** Before appending to a non-empty vote or security file,
  check the final byte; if it is not `'\n'`, write a leading `'\n'`. Terminate
  each record with `'\n'`. Check stream state after writing, `flush()`, and
  `close()`. Only after a verified close does `User::recordVote()` update
  `id = nextId` and `main()` append the voter to `users`.
- **Load-once/cache design:** Load and validate `votes_recorded.txt` once per
  normal voter run into `users` (`vector<User>`). Admin uses a separate
  validation attempt to produce diagnostics, then displays both files
  read-only.
- **Classes, enum, and compiler flags:** `User`, `SystemMessage`, and
  `MalformedFileException` are classes; `MessageAudience` is a scoped
  `enum class` (`Voter`, `Admin`). The intended command is
  `g++ -std=c++17 -Wall -Wextra -pedantic`; verify the actual command and
  warnings instead of assuming the existing executable proves a clean build.

## 🧱 Data Dictionary and Design Choice

| Name | Type | Valid range / values | Purpose | Persistent? |
|---|---|---|---|---|
| `MIN_NAME_PART_LENGTH` | `constexpr unsigned int` | `2` | Minimum length for trimmed `firstName` and `lastName` | No |
| `MAX_FIRST_NAME_LENGTH` | `constexpr unsigned int` | `20` | Maximum length for trimmed `firstName` | No |
| `MAX_LAST_NAME_LENGTH` | `constexpr unsigned int` | `40` | Maximum length for trimmed `lastName` | No |
| `MAX_FULL_NAME_LENGTH` | `constexpr unsigned int` | `61` | Maximum length for `fullName` (`firstName + " " + lastName`) | No |
| `VOTER_BASE_TOTAL` | `constexpr unsigned int` | Currently `4` | Configured vote total at which election closes and winner check occurs | No |
| `MAX_TRIES` | `constexpr unsigned int` | `3` | Maximum input attempts for name parts and ballot entry | No |
| `VOTES_RECORD_FILENAME` | `const std::string` | `"votes_recorded.txt"` | Fixed filename for persisted vote records | Fixed constant |
| `SECURITY_LOG_FILENAME` | `const std::string` | `"security_log.txt"` | Fixed filename for security/integrity incident logging | Fixed constant |
| `id` (`ID`) | `unsigned int` | `0` (unsaved in memory); `1` through `VOTER_BASE_TOTAL` persisted | Sequential vote record ID preserving insertion order | Yes, in vote record |
| `eid` (`EID`) | `unsigned int` | `1` upward (auto-incrementing by `1` per incident) | Sequential event/incident ID in `security_log.txt` | Yes, in security log |
| `firstName` | `std::string` | Trimmed (`" \t"`); `2–20` chars; alphabetic per `std::isalpha()` with at most one internal hyphen, or case-insensitive `"admin"` | Collect and validate voter first name (or admin trigger) | No |
| `lastName` | `std::string` | Trimmed (`" \t"`); `2–40` chars; alphabetic per `std::isalpha()` with at most one internal hyphen | Collect and validate voter last name | No |
| `fullName` | `std::string` | `firstName + " " + lastName`; max `MAX_FULL_NAME_LENGTH` (`61`) | Voter identity and case-insensitive duplicate checking | Yes, in vote record |
| `party` | `std::string` | `""` pre-vote; strictly `"Elves"` or `"Dwarves"` after valid vote | Stores voter's selected party | Yes, in vote record |
| `alreadyVoted` | `bool` | `false` pre-vote; `true` after `castVote()` or file load | Enforces `User` lifecycle state transitions | Derived on load |
| `voteEpoch` | `long` | `0` before vote; non-negative Unix timestamp after vote | Supplies chronological time-order for tie-breaking | Yes, in vote record |
| `dateVotedStr` | `std::string` | `""` before vote; `Month d, yyyy` date string (e.g., `"December 8, 2026"`) | Human-readable vote/log date | Yes, in vote/log record |
| `timeVotedStr` | `std::string` | `""` before vote; local `h:mm:ss am/pm` string, without timezone abbreviation | Human-readable vote/log time | Yes, in vote/log record |
| `users` | `std::vector<User>` | `0` through `VOTER_BASE_TOTAL` valid `User` records during normal operation | Single-load in-memory cache for duplicate checks, count, and winner tally | No; loaded from file |
| `systemMessages` | `std::vector<SystemMessage>` | Centralized codes `100–107`, `150–159`, and `500–506` | Message/error lookup table with audience metadata | No |

## 🏛️ Multi-File Architecture & Unit Responsibilities

### Compile-Milestone File Layout
- **`Constants.h`** — Name limits, `VOTER_BASE_TOTAL`, `MAX_TRIES`, and fixed vote/security filenames.
- **`SystemMessage.h` / `SystemMessage.cpp`** — `MessageAudience` (`enum class`), `SystemMessage` (`class`), `MalformedFileException` (`class`), `buildSystemMessages()`, and `getSystemMessage()`.
- **`User.h` / `User.cpp`** — `User` (`class`) with private state, new-voter and historical-record constructors, `castVote()`, `recordVote()`, `formatTimestamp()`, and const getters.
- **`ElectionUtils.h` / `ElectionUtils.cpp`** — `trim()`, `toLowerStr()`, `readLine()`, name validation, malformed-file checking, vote loading, security-event logging, duplicate search, winner declaration, and the admin file view.
- **`Main.cpp`** — `main()` orchestrating the one-voter workflow, retry loops, admin path, vote loading, duplicate handling, persistence, cache update, and threshold check.
- **`election.exe`** — Compile-milestone executable; source and reproducible build instructions remain the submission evidence.

### Build Command

> `g++ -std=c++17 -Wall -Wextra -pedantic Main.cpp User.cpp ElectionUtils.cpp SystemMessage.cpp -o election`

### Unit and Responsibility Overview

| Unit | Responsibility |
|---|---|
| `Constants.h` | Defines unsigned compile-time name limits, `VOTER_BASE_TOTAL`, `MAX_TRIES`, and fixed vote/log filenames. |
| `SystemMessage` (`class`) & `MessageAudience` (`enum class`) | Encapsulates `code` (`int`), `audience` (`Voter` or `Admin`), and `message` (`string`). Populated once by `buildSystemMessages()` and queried via `getSystemMessage(table, code)`. |
| `MalformedFileException` (`class`) | Inherits `std::runtime_error`; carries an integer code and incident type for voter-file validation and admin diagnostics. Unreadable vote files use code `500`; malformed-data codes include `501–505`. |
| `User` (`class`) | Encapsulates `id`, `fullName`, `party`, `alreadyVoted`, `voteEpoch`, `dateVotedStr`, `timeVotedStr`. Pre-vote defaults: `id = 0`, `alreadyVoted = false`, `voteEpoch = 0`, empty strings. Historical loader constructor sets `alreadyVoted = true` and preserves loaded timestamps. |
| `User::castVote(char choice)` | Rejects if `alreadyVoted` is true. Maps `A`/`a` to `"Elves"` and `B`/`b` to `"Dwarves"`, sets `alreadyVoted`, captures `voteEpoch`, and formats the date/time strings. |
| `User::recordVote(const std::string& filename, unsigned int nextId)` | Rejects if `!alreadyVoted || nextId == 0`. Ensures a leading newline if a non-empty file lacks a trailing newline; writes `nextId|date|time|epoch|fullName|party\n`; checks stream state after write, `flush()`, and `close()`; assigns `id = nextId` only on verified success. |
| `User::formatTimestamp(long epoch, std::string& outDate, std::string& outTime)` | Formats date as `Month d, yyyy` and time as local `h:mm:ss am/pm`, without timezone abbreviation, for vote and security records. |
| `trim(text, charsToTrim)` / `toLowerStr(text)` / `readLine(prompt, text)` | Reusable string and safe input helpers (`readLine` returns `false` on EOF). |
| `isValidNamePart(part, minLen, maxLen)` / `isValidFullName(first, last)` | Enforces `std::isalpha()` characters, at most one non-edge hyphen, part lengths (`2–20`, `2–40`), and joined `fullName <= MAX_FULL_NAME_LENGTH` (`61`). |
| `loadVoteRecordsFile(filename, users)` / `isMalformedFile(...)` | Loads once and checks six fields, non-empty values, sequential IDs through `VOTER_BASE_TOTAL`, numeric epoch, exact party labels, duplicate names, blank lines, and overflow. Missing file is empty; unreadable or malformed data throws `MalformedFileException`. It does not validate loaded name grammar or full date/time formats. |
| `logSecurityEvent(logFilename, incidentType, details)` | Scans existing `security_log.txt` for the largest parseable `EID`, ensures newline-safe append, and writes `EID|date|time|epoch|type|details\n`. Details are not sanitized by the current code. |
| `hasVoted(users, fullName)` | Case-insensitive search across cached `const vector<User>& users`. |
| `declareWinner(users, systemMessages)` | Uses the cached const vector, counts each party, displays the tally and a majority winner, or attempts the v3 second-to-last tie-breaker. `Main.cpp` labels tie handling nonfunctional. |
| `displayAdminFileView(votesFilename, logFilename, systemMessages)` | Attempts to validate vote data, displays exception details if needed, and prints both files read-only. Does not log incidents. |
| `main()` | Executes welcome, name/admin flow, single-pass vote loading, role-appropriate error handling, threshold closure, duplicate check/logging, ballot retries, verified save, cache update, and winner check. Each run handles one voter. |

### Class and Function Tables (Required Format)

The class/function plan specifies `Method | Signature | Behavior | Status` for
class methods and `Function | Signature | Behavior | Status` for global
functions. These tables follow that format and describe the compile-milestone
source. “Implemented” means the declaration/implementation is present; it does
not claim a runtime test passed.

#### Class Summary

| Class or type | Private state / invariant | Public API and responsibility | Status |
|---|---|---|---|
| `User` | Private `id`, `fullName`, `party`, `alreadyVoted`, `voteEpoch`, `dateVotedStr`, `timeVotedStr`. A successful vote has a valid party, `alreadyVoted == true`, and timestamp fields set. | Constructors, const getters, `castVote()`, `recordVote()`, and `formatTimestamp()`; represents a new or loaded voter. | Implemented |
| `SystemMessage` | Private `code`, `audience`, and `message`. | Constructor and const getters; represents one centralized voter/admin message. | Implemented |
| `MalformedFileException` | Inherits `std::runtime_error`; stores private error `code` and `incidentType`. | Constructor and getters; carries file-validation details to normal/admin handling. | Implemented |
| `MessageAudience` | Scoped values `Voter` and `Admin`. | Labels the intended audience of each `SystemMessage`. | Implemented |

#### Public Class Methods

| Method | Signature | Behavior | Status |
|---|---|---|---|
| `User` default constructor | `User()` | Initializes an unsaved user with `id == 0`, empty strings, `alreadyVoted == false`, and `voteEpoch == 0`. | Implemented |
| `User` new-voter constructor | `explicit User(const std::string& fullName)` | Initializes a new unsaved user and stores the supplied name. | Implemented |
| `User` historical-record constructor | `User(unsigned int id, const std::string& dateVotedStr, const std::string& timeVotedStr, long voteEpoch, const std::string& fullName, const std::string& party)` | Loads a persisted record and sets `alreadyVoted == true`. | Implemented |
| `User::getId` | `unsigned int getId() const` | Returns the record ID. | Implemented |
| `User::getFullName` | `const std::string& getFullName() const` | Returns the stored name read-only. | Implemented |
| `User::getParty` | `const std::string& getParty() const` | Returns the selected party read-only. | Implemented |
| `User::hasAlreadyVoted` | `bool hasAlreadyVoted() const` | Returns the vote-state flag. | Implemented |
| `User::getVoteEpoch` | `long getVoteEpoch() const` | Returns the vote epoch. | Implemented |
| `User::getDateVotedStr` | `const std::string& getDateVotedStr() const` | Returns the formatted vote date read-only. | Implemented |
| `User::getTimeVotedStr` | `const std::string& getTimeVotedStr() const` | Returns the formatted vote time read-only. | Implemented |
| `User::castVote` | `bool castVote(char choice)` | Accepts A/a or B/b once; sets party, state, epoch, date, and time, and returns success/failure. | Implemented |
| `User::recordVote` | `bool recordVote(const std::string& filename, unsigned int nextId)` | Appends and verifies a record; assigns the ID only after successful close; returns success/failure. | Implemented |
| `User::formatTimestamp` | `static void formatTimestamp(long epoch, std::string& outDate, std::string& outTime)` | Writes formatted date/time through output references. | Implemented |
| `SystemMessage` constructor | `SystemMessage(int code, MessageAudience audience, const std::string& message)` | Initializes one message entry. | Implemented |
| `SystemMessage::getCode` | `int getCode() const` | Returns the stored message code. | Implemented |
| `SystemMessage::getAudience` | `MessageAudience getAudience() const` | Returns the intended audience. | Implemented |
| `SystemMessage::getMessage` | `const std::string& getMessage() const` | Returns the stored message read-only. | Implemented |
| `MalformedFileException` constructor | `MalformedFileException(int code, const std::string& incidentType, const std::string& details)` | Initializes the runtime-error text and stores its code/type. | Implemented |
| `MalformedFileException::getCode` | `int getCode() const` | Returns the stored diagnostic code. | Implemented |
| `MalformedFileException::getIncidentType` | `const std::string& getIncidentType() const` | Returns the stored incident type read-only. | Implemented |

#### Global Functions

| Function | Signature | Behavior | Status |
|---|---|---|---|
| `buildSystemMessages` | `std::vector<SystemMessage> buildSystemMessages()` | Builds the centralized message table. | Implemented |
| `getSystemMessage` | `const std::string& getSystemMessage(const std::vector<SystemMessage>& table, int code)` | Looks up a message by code; throws `std::out_of_range` if absent. | Implemented |
| `trim` | `std::string trim(const std::string& text, const std::string& charsToTrim)` | Returns a trimmed copy without modifying the input. | Implemented |
| `toLowerStr` | `std::string toLowerStr(const std::string& text)` | Returns a lowercase copy for case-insensitive comparisons. | Implemented |
| `readLine` | `bool readLine(const std::string& prompt, std::string& text)` | Displays the prompt, writes input through `text`, and returns `false` on EOF. | Implemented |
| `isValidNamePart` | `bool isValidNamePart(const std::string& part, int minLen, int maxLen)` | Returns whether the part meets character and length rules. | Implemented |
| `isValidFullName` | `bool isValidFullName(const std::string& first, const std::string& last)` | Checks both parts and the joined-name limit. | Implemented |
| `isMalformedFile` | `bool isMalformedFile(const std::vector<std::string>& lines, int& outCode, std::string& outIncidentType, std::string& outDetails)` | Returns whether file data is malformed; reports code/type/details via output references. | Implemented |
| `loadVoteRecordsFile` | `void loadVoteRecordsFile(const std::string& filename, std::vector<User>& users)` | Clears/fills `users` by reference; missing file is empty; malformed/unreadable data throws `MalformedFileException`. | Implemented |
| `logSecurityEvent` | `bool logSecurityEvent(const std::string& logFilename, const std::string& incidentType, const std::string& details)` | Appends an event and returns whether write, flush, and close succeeded. | Implemented |
| `hasVoted` | `bool hasVoted(const std::vector<User>& users, const std::string& fullName)` | Searches the collection read-only for a case-insensitive duplicate. | Implemented |
| `declareWinner` | `void declareWinner(const std::vector<User>& users, const std::vector<SystemMessage>& systemMessages)` | Displays tally and majority; attempts the tie-break, which `Main.cpp` labels nonfunctional and unverified. | Present; tie behavior unresolved |
| `displayAdminFileView` | `void displayAdminFileView(const std::string& votesFilename, const std::string& logFilename, const std::vector<SystemMessage>& systemMessages)` | Displays validation diagnostics and raw vote/security files without writing to them. | Implemented |
| `main` | `int main()` | Coordinates a one-voter run, retries, loading, duplicate handling, persistence, cache update, and threshold closure. | Implemented |

#### Internal File-Scope Helpers

These anonymous-namespace helpers are implementation details rather than public
module APIs; they are listed for completeness in the same signature/behavior/
status format.

| Function | Signature | Behavior | Status |
|---|---|---|---|
| `splitPipeFields` | `std::vector<std::string> splitPipeFields(const std::string& line)` | Splits one record at pipe delimiters. | Implemented |
| `parseStrictUnsignedInt` | `bool parseStrictUnsignedInt(const std::string& text, unsigned int& outValue)` | Accepts digits only, checks range, and writes the parsed value through `outValue`. | Implemented |
| `parseStrictNonNegativeLong` | `bool parseStrictNonNegativeLong(const std::string& text, long& outValue)` | Accepts nonnegative digits only, checks range, and writes the parsed value through `outValue`. | Implemented |
| `logFileNeedsLeadingNewline` | `bool logFileNeedsLeadingNewline(const std::string& filename)` | Checks whether appending to a nonempty log requires a leading newline. | Implemented |
| `isChronologicallyAfter` | `bool isChronologicallyAfter(const User& lhs, const User& rhs)` | Compares vote epochs, then IDs when epochs match. | Implemented; used by unresolved tie-break |
| `printRawFileReadOnly` | `void printRawFileReadOnly(const std::string& filename, int unreadableCode, const std::vector<SystemMessage>& systemMessages)` | Prints a file or the corresponding unreadable diagnostic without modifying it. | Implemented |
| `fileNeedsLeadingNewline` | `bool fileNeedsLeadingNewline(const std::string& filename)` | Checks whether appending a vote record requires a leading newline. | Implemented |

The signatures explicitly show parameters and results. `readLine()` returns
input through `std::string&`; `loadVoteRecordsFile()` fills
`std::vector<User>&`; and read-only collection functions accept
`const std::vector<User>&`. Runtime test outcomes belong in the test evidence,
not in the source-presence status above.

## 🔄 Detailed Algorithm

```text
INITIALIZE systemMessages = buildSystemMessages()
DISPLAY welcome message 100

FOR attempt = 1 to MAX_TRIES (3)
    IF readLine(message 101, rawFirst) fails
        DISPLAY message 158 and EXIT
    SET firstName = trim(rawFirst, " \t")
    IF toLowerStr(firstName) == "admin"
        CALL displayAdminFileView(vote file, security log, systemMessages)
        EXIT
    IF isValidNamePart(firstName, MIN_NAME_PART_LENGTH, MAX_FIRST_NAME_LENGTH)
        ACCEPT firstName
        BREAK name loop
    DISPLAY message 103 (invalid name)
END FOR
IF firstName was not accepted
    DISPLAY message 104 and EXIT

FOR attempt = 1 to MAX_TRIES (3)
    IF readLine(message 102, rawLast) fails
        DISPLAY message 158 and EXIT
    SET lastName = trim(rawLast, " \t")
    IF isValidFullName(firstName, lastName)
        ACCEPT lastName
        BREAK name loop
    DISPLAY message 103 (invalid name)
END FOR
IF lastName was not accepted
    DISPLAY message 104 and EXIT
SET fullName = firstName + " " + lastName

INITIALIZE users as vector<User>
TRY
    loadVoteRecordsFile(VOTES_RECORD_FILENAME, users)
CATCH MalformedFileException ex
    IF logSecurityEvent(SECURITY_LOG_FILENAME, ex.getIncidentType(), ex.what()) fails
        DISPLAY message 157
        EXIT with error status
    DISPLAY message 155
    EXIT with error status
END TRY

IF users.size() >= VOTER_BASE_TOTAL
    DISPLAY message 152 (election closed; no security event)
    CALL declareWinner(users, systemMessages)
    EXIT
END IF

IF hasVoted(users, fullName)
    IF logSecurityEvent(SECURITY_LOG_FILENAME, "DUPLICATE_VOTE_ATTEMPT", fullName) fails
        DISPLAY message 157
        EXIT with error status
    DISPLAY message 105 (duplicate voter) and EXIT
END IF

CREATE currentVoter(fullName)
FOR attempt = 1 to MAX_TRIES (3)
    IF readLine(message 106, rawBallot) fails
        DISPLAY message 158 and EXIT
    SET choiceInput = trim(rawBallot, " \t")
    IF choiceInput.length() == 1 AND currentVoter.castVote(choiceInput[0])
        ACCEPT ballot
        BREAK ballot loop
    DISPLAY message 107 (invalid ballot)
END FOR
IF ballot was not accepted
    DISPLAY message 150 and EXIT

SET nextId = users.size() + 1
IF currentVoter.recordVote(VOTES_RECORD_FILENAME, nextId) fails
    IF logSecurityEvent(SECURITY_LOG_FILENAME, "WRITE_FAILURE", fullName) fails
        DISPLAY message 157
    ELSE
        DISPLAY message 156
    EXIT with error status
END IF

APPEND currentVoter to cached users vector
DISPLAY message 151 and currentVoter.getParty()

IF users.size() == VOTER_BASE_TOTAL
    DISPLAY message 152 (election closed)
    CALL declareWinner(users, systemMessages)
END IF
EXIT
END