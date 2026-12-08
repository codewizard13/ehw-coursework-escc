<!-- Custom stylesheet -->
<link rel="stylesheet" href="../../_css/main.css">

<!-- Site logo -->
![Site Logo](/_pix/logos/logo-ehw-kb-h32.png)

> [🏚️ README](../../../README.md) | [📁 Courses](../../index.md) | [📚 Vocabulary](../../Vocabulary.md) | [🗓️ Assignments Schedule](../Assignments_Schedule.md) | [🔖 Bookmark](#bookmark)

# 🗳️ Algorithmic Blueprint v3: Simple Election Simulator

> --- --- ---
> - **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
> - **Assignment:** Week 16 — Capstone: The Object-Oriented Logic & Architecture Challenge
> - **Author:** Eric L. Hepperle
> - **Program:** FINAL-CAPSTONE: Simple Election Simulator
> - **Blueprint date:** 2026-12-08, 12:25 pm
> - **Target Build:** Multi-File C++17 (`g++ -std=c++17 -Wall -Wextra -pedantic`)
> --- --- ---

## 🎯 Problem Statement

This project models a console election in which voters choose between
`"Elves"` and `"Dwarves"`. The program trims voter input, strictly validates
name characters and lengths, and uses a `MAX_TRIES` (`3`) retry loop for
voter name parts and ballot choices. During normal operation it loads and
validates `votes_recorded.txt` once into an in-memory `vector<User>` and uses
that cache for case-insensitive duplicate-vote prevention, vote counting,
sequential `ID` tracking, and winner calculation. A vote is appended only
after a newline-safe write is verified; the election declares a majority
winner or applies its defined tie-breaker at `VOTER_BASE_TOTAL` (`4`).
Timestamps use `F j, Y` (date) and `g:i:s a T` (time). File integrity
issues, vote-base overflows, write failures, and interactive duplicate
login attempts are logged with sequential `EID` numbers to
`security_log.txt`. Errors and status messages are retrieved from a
centralized `SystemMessage` dictionary: regular voters receive vague
`100`-series messages, while any-case `"admin"` (with blank `lastName`)
enters a read-only diagnostic mode with `500`-series exception details and
file inspection. The project uses an Option A multi-file OOP layout compiled
with `g++ -std=c++17 -Wall -Wextra -pedantic`.

## ⚖️ Rules and Decisions

| ID | Rule | Valid example | Invalid example / outcome |
|---|---|---|---|
| R1 | Prompt for `firstName` and `lastName` separately, trim `" \t"` with `trim(text, charsToTrim)`, and allow only `A–Z`, `a–z`, and `-`. The trimmed first name is 2–20 characters, the last name 2–40, and their joined `fullName` is at most 60 characters. Retry invalid parts up to `MAX_TRIES` (`3`); stop cleanly when exhausted. | `Jane`, `Doe`; surrounding spaces/tabs are removed before validation | `J`, `Mary Jane`, `O'Neil`, digits, `|`, controls, overlong parts, or full name over 60; retry up to 3 times then stop |
| R2 | Compare `fullName` case-insensitively against cached `users`. On a healthy file, an interactive duplicate attempt logs a `DUPLICATE_VOTE_ATTEMPT` incident to `security_log.txt`, displays a polite `100`-series message (`155`), and stops before the ballot without writing to `votes_recorded.txt`. Duplicate names already inside `votes_recorded.txt` log `DUPLICATE_IN_FILE` (`503`) and trigger role-based error handling. | `jANE dOE` is blocked and logged if `Jane Doe` is cached | Duplicate names found during file load are integrity errors (`503`), not interactive duplicates |
| R3 | Trim ballot input with `trim(choice, " \t")`; exactly one character is required: `A`/`a` selects `"Elves"` and `B`/`b` selects `"Dwarves"`. Retry invalid, empty, or multi-character input up to `MAX_TRIES` (`3`); then stop cleanly. | `" a "` selects `"Elves"` | `C`, empty input, or `AB`; retry up to 3 times then stop |
| R4 | Count a vote only if `recordVote()` succeeds. Append safely to a non-empty file even when its last byte is not `'\n'`; terminate every new record with `'\n'`; verify stream state after writing, after `flush()`, and after `close()`. Add `currentUser` to cached `users` only after verified success. On failure, log `WRITE_FAILURE` to `security_log.txt`. | Verified append followed by in-memory cache append | Failed write: log `WRITE_FAILURE`, display `157`, do not count, do not cache, do not call `declareWinner()` |
| R5 | `VOTER_BASE_TOTAL` is `4`. At startup, `>= 5` valid records is an overflow error (`VOTER_BASE_OVERFLOW` / `505`): log and reject (`159` for voters; `505` for admin). Exactly `4` at startup is a normal closed election (`104`): display results without logging to `security_log.txt`. After a successful vote, `4` triggers winner calculation; fewer than `4` leaves the election open (`105`). | Four valid records: display results and close | Five or more: log and reject; fewer than four after a vote: no winner |
| R6 | A missing (`ENOENT`) or zero-byte vote file is a valid empty first run. Unreadable files (`501`) and malformed records (`502`–`504`) are errors. Strip trailing `'\r'` from each line; an internal blank or whitespace-only line (`BLANK_LINE_IN_FILE`) is malformed. Each record must satisfy the strict six-field format and validation policy below. | Missing file loads zero records; CRLF line ending is normalized | Blank internal line, invalid field, wrong delimiter count, non-sequential ID, or suspect party casing |
| R7 | If tied, the party of the second-to-last voter wins—among the final two ballots chronologically, the earlier ballot breaks the tie (comparing `voteEpoch`, then `ID` if epochs match). The file is sequential append-only, so `ID` preserves insertion order. Guard access with `users.size() >= 2`. | At a 2–2 tie, the earlier of the final two votes determines the winner | Indexing the second-to-last record without the `users.size() >= 2` guard |
| R8 | Entering any case of `"admin"` (checked via `toLowerStr(firstName) == "admin"` after trimming) at the `firstName` prompt leaves `lastName` blank (`""`) and immediately enters read-only diagnostic mode: skip `lastName` and ballot, consume no voter slot, and never write `admin` to `votes_recorded.txt`. On a healthy/empty file, display read-only contents (`displayAdminFileView`) and exit (`107`). On file load, integrity, or overflow errors, log the incident; `admin` gets a caught `MalformedFileException`, `500`-series detail, and read-only file dump, while regular voters receive only a vague `100`-series message (`158` or `159`). | `"Admin"`, `"ADMIN"`, or `"aDmIn"` at first-name prompt displays read-only view and exits | Admin mode must never cast, append, or otherwise alter `votes_recorded.txt` |
| R9 | If `readLine()` encounters EOF at first name, last name, or ballot, exit cleanly without a partial vote using the centralized dictionary (`154`). Because `"admin"` is identified at `firstName` and skips `lastName` and ballot, EOF at `firstName` occurs before admin status is known and uses `154` (code `506` remains reserved in the dictionary for stage-specific admin EOF diagnostics). | EOF is handled and the program exits cleanly | Treating EOF as an empty name or ballot and continuing |

### Policy Notes

- **Trimming and name validation:** Apply `trim(text, " \t")` before
  validating each entered name and ballot choice. Name parts permit only
  uppercase letters (`A–Z`), lowercase letters (`a–z`), and hyphen (`-`);
  no internal spaces, pipe characters, digits, other punctuation, or control
  characters. Check part bounds (`2–20` first, `2–40` last) and then the
  joined full-name limit (`<= 60`).
- **Timestamp format (`F j, Y g:i:s a T`):**
  - `dateVotedStr` uses `F j, Y` (full English month name, day of month
    without leading zero, comma + space, 4-digit year; e.g.,
    `"December 8, 2026"`).
  - `timeVotedStr` uses `g:i:s a T` (12-hour hour without leading zero,
    2-digit minutes and seconds, lowercase `am`/`pm`, and local timezone
    abbreviation via `%Z` with any `|` sanitized; e.g., `"12:25:00 pm CST"`).
  - Formatted cleanly via `User::formatTimestamp(epoch, outDate, outTime)`
    for both vote records and security log entries.
- **Vote record format (`votes_recorded.txt`):** Each persisted vote is one
  pipe-delimited line in the exact order `ID|date|time|epoch|name|party`.
  There must be exactly five `|` characters and six non-empty fields. Every
  written line ends in `'\n'`.
- **Malformed record criteria:**
  - `ID`: digits only, valid `unsigned int` from `1` through
    `2 * VOTER_BASE_TOTAL` (`1–8`); `0` is reserved for an unsaved in-memory
    `User`. Persisted IDs must be unique and sequential by file order
    starting at `1` (`parsedId == users.size() + 1`).
  - `date` and `time`: non-empty strings containing no `|`.
  - `epoch`: digits only and a valid non-negative `long`.
  - `name`: valid full name (single separating space, first part `2–20`,
    last part `2–40`, joined length `<= 60`, `A–Z`/`a–z`/`-` only) and must
    not duplicate a name already loaded from this file, ignoring case.
  - `party`: must **strictly** match `"Elves"` or `"Dwarves"`. Casing
    variants such as `"ELVES"`, `"elves"`, `"eLves"`, and `"dwarves"` are
    flagged as `SUSPECT_PARTY_CASING` (`504`); unknown values are flagged
    as `INVALID_PARTY` (`504`).
- **Line endings and empty lines:** Strip trailing `'\r'` from each line
  using `trim(line, "\r")` so Windows `\r\n` does not contaminate `party`.
  A normal trailing `'\n'` at EOF is handled by `getline()`. An unexpected
  blank or whitespace-only line inside the file is flagged as
  `BLANK_LINE_IN_FILE` (`502`).
- **Security log format (`security_log.txt`):** Each security/integrity
  incident appends one newline-safe pipe-delimited line in the format
  `EID|date|time|epoch|type|details`, where:
  - `EID`: sequential `unsigned int` event/incident ID starting at `1` and
    auto-incrementing by `1` (determined by scanning existing `EID`s in
    `security_log.txt` before appending).
  - `date` and `time`: `F j, Y` and `g:i:s a T`.
  - `epoch`: non-negative `long` Unix timestamp.
  - `type`: incident category string (e.g., `UNREADABLE_FILE`,
    `BLANK_LINE_IN_FILE`, `INVALID_FIELD_COUNT`, `EMPTY_FIELD`, `INVALID_ID`,
    `NON_SEQUENTIAL_OR_OUT_OF_RANGE_ID`, `INVALID_EPOCH`,
    `INVALID_NAME_IN_FILE`, `DUPLICATE_IN_FILE`, `SUSPECT_PARTY_CASING`,
    `INVALID_PARTY`, `VOTER_BASE_OVERFLOW`, `DUPLICATE_VOTE_ATTEMPT`,
    `WRITE_FAILURE`).
  - `details`: descriptive reason with any `|`, `\n`, or `\r` sanitized to `'/'`.
- **File state and role handling:** Missing (`errno == 0 || errno == ENOENT`)
  and zero-byte files both mean zero valid records. Unreadable or malformed
  files throw `MalformedFileException`, log to `security_log.txt`, and
  reject voting. Regular voters receive only vague `100`-series messages
  (`158` for general file/integrity issues; `159` for overflow). Admin mode
  catches `MalformedFileException`, displays `Malformed File Exception [code]:
  <500-series message> (<details>)`, and shows the read-only file dump.
- **Vote threshold:** `>= VOTER_BASE_TOTAL + 1` (`>= 5`) logs
  `VOTER_BASE_OVERFLOW` (`"total votes recorded exceeds voter base"`) and
  stops before ballot (`159` for voters; `505` for admin). Exactly `4` valid
  records is a normal closed state (not logged to `security_log.txt`),
  displays `104`, and shows election results.
- **Append safety and write verification:** Before appending to an existing
  non-empty `votes_recorded.txt` (or `security_log.txt`), check the final
  byte; if it is not `'\n'`, write a leading `'\n'` first. Terminate each
  record with `'\n'`. Check stream state (`!outFile.fail()`) after writing,
  after `flush()`, and after `close()`. Only after verified `close()` does
  `User::recordVote()` update `id = nextId` and `main()` append `currentUser`
  to `users`.
- **Centralized message dictionary (`SystemMessage`):** All user-facing and
  admin-facing prompts, status lines, and errors live in one
  `vector<SystemMessage>` (`buildSystemMessages()`):
  - `100–107`: prompts, status, and closing messages (`MessageAudience::Voter`).
  - `150–159`: vague, polite voter error messages (`MessageAudience::Voter`).
  - `500–506`: admin diagnostic/exception messages (`MessageAudience::Admin`).
  - Decimal `int` codes (`100`-series, not `000`-prefixed literals) avoid
    C++ octal literal compilation errors on `008`/`009`.
- **Class, enum, and compiler style:** Use `class` for `User`,
  `SystemMessage`, and `MalformedFileException`; use scoped `enum class` for
  `MessageAudience` (`Voter`, `Admin`). Compile cleanly with zero warnings
  under `g++ -std=c++17 -Wall -Wextra -pedantic` (ensuring signed/unsigned
  safety with `unsigned int MAX_TRIES` and `std::size_t`).
- **Prime Directive:** Load and validate `votes_recorded.txt` once per run
  into `users` (`vector<User>`). Retire `getTotalVotes()`. Only mutate
  cached `users` in memory after a verified `recordVote()` write.

## 🧱 Data Dictionary and Design Choice

| Name | Type | Valid range / values | Purpose | Persistent? |
|---|---|---|---|---|
| `MIN_NAME_PART_LENGTH` | `const int` | `2` | Minimum length for trimmed `firstName` and `lastName` | No |
| `MAX_FIRST_NAME_LENGTH` | `const int` | `20` | Maximum length for trimmed `firstName` | No |
| `MAX_LAST_NAME_LENGTH` | `const int` | `40` | Maximum length for trimmed `lastName` | No |
| `MAX_FULL_NAME_LENGTH` | `const int` | `60` | Maximum length for `fullName` (`firstName + " " + lastName`) | No |
| `VOTER_BASE_TOTAL` | `const int` | `4` | Exact vote total at which election closes and winner check occurs | No |
| `MAX_TRIES` | `const unsigned int` | `3` | Maximum input attempts for name parts and ballot entry | No |
| `VOTES_RECORD_FILENAME` | `const string` | `"votes_recorded.txt"` | Fixed filename for persisted vote records | Fixed constant |
| `SECURITY_LOG_FILENAME` | `const string` | `"security_log.txt"` | Fixed filename for security/integrity incident logging | Fixed constant |
| `id` (`ID`) | `unsigned int` | `0` (unsaved in memory); `1` to `2 * VOTER_BASE_TOTAL` (`1–8`) persisted | Sequential auto-increment vote record ID preserving insertion order | Yes, in vote record |
| `eid` (`EID`) | `unsigned int` | `1` upward (auto-incrementing by `1` per incident) | Sequential event/incident ID in `security_log.txt` | Yes, in security log |
| `firstName` | `string` | Trimmed (`" \t"`); `2–20` chars; `A–Z`, `a–z`, `-` only (or any-case `"admin"`) | Collect and validate voter first name (or admin trigger) | No |
| `lastName` | `string` | Trimmed (`" \t"`); `2–40` chars; `A–Z`, `a–z`, `-` only (`""` for admin) | Collect and validate voter last name | No |
| `fullName` | `string` | Valid `firstName` + `" "` + `lastName`; max `60` chars | Voter identity and case-insensitive duplicate checking | Yes, in vote record |
| `party` | `string` | `""` pre-vote; strictly `"Elves"` or `"Dwarves"` after valid vote | Stores voter's selected party | Yes, in vote record |
| `alreadyVoted` | `bool` | `false` pre-vote; `true` after `castVote()` or file load | Enforces `User` lifecycle state transitions | Derived on load |
| `voteEpoch` | `long` | `0` before vote; non-negative Unix timestamp after vote | Supplies chronological time-order for tie-breaking | Yes, in vote record |
| `dateVotedStr` | `string` | `""` before vote; `F j, Y` formatted date string (e.g., `"December 8, 2026"`) | Human-readable vote/log date | Yes, in vote/log record |
| `timeVotedStr` | `string` | `""` before vote; `g:i:s a T` formatted time string (e.g., `"12:25:00 pm CST"`) | Human-readable vote/log time | Yes, in vote/log record |
| `users` | `vector<User>` | `0` to `VOTER_BASE_TOTAL` valid `User` records during normal operation | Single-load in-memory cache for duplicate checks, count, and winner tally | No; cached from file |
| `systemMessages` | `vector<SystemMessage>` | Centralized `100`-series (`100–107`, `150–159`) and `500`-series (`500–506`) | Single-source-of-truth message/error lookup table | No |

## 🏛️ Multi-File Architecture & Unit Responsibilities

### Option A File Layout
- **`SystemMessage.h` / `SystemMessage.cpp`** — `MessageAudience` (`enum class`), `SystemMessage` (`class`), `buildSystemMessages()`, `getSystemMessage()`.
- **`User.h` / `User.cpp`** — `User` (`class`) with private state, pre-vote & historical loader constructors, `castVote()`, `recordVote()`, `formatTimestamp()`, and `const` getters.
- **`ElectionHelpers.h` / `ElectionHelpers.cpp`** — Constants, `MalformedFileException` (`class`), `trim()`, `toLowerStr()`, `readLine()`, `isValidNamePart()`, `isValidFullName()`, `loadVoteRecordsFile()`, `isMalformedFile()`, `logSecurityEvent()`, `hasVoted()`, `declareWinner()`, `displayAdminFileView()`.
- **`Election-Sim.cpp`** — `main()` orchestrating the full election and admin diagnostic flow.

Build command:
`g++ -std=c++17 -Wall -Wextra -pedantic SystemMessage.cpp User.cpp ElectionHelpers.cpp Election-Sim.cpp -o Election-Sim`

### Class and Function Table

| Unit | Responsibility |
|---|---|
| `SystemMessage` (`class`) & `MessageAudience` (`enum class`) | Encapsulates `code` (`int`), `audience` (`Voter` or `Admin`), and `message` (`string`). Populated once by `buildSystemMessages()` and queried via `getSystemMessage(table, code)`. |
| `MalformedFileException` (`class`) | Inherits `std::runtime_error`; carries `int code` (`501–505`) and `string incidentType` (e.g., `DUPLICATE_IN_FILE`, `SUSPECT_PARTY_CASING`, `VOTER_BASE_OVERFLOW`) for `security_log.txt` and `admin` `500`-series display. |
| `User` (`class`) | Encapsulates `id`, `fullName`, `party`, `alreadyVoted`, `voteEpoch`, `dateVotedStr`, `timeVotedStr`. Pre-vote defaults: `id = 0`, `alreadyVoted = false`, `voteEpoch = 0`, empty strings. Historical loader constructor sets `alreadyVoted = true` and preserves loaded timestamps. |
| `User::castVote(char choice)` | Rejects if `alreadyVoted` is true. Validates `A`/`a` (`"Elves"`) or `B`/`b` (`"Dwarves"`), sets `alreadyVoted = true`, captures `voteEpoch`, and formats `dateVotedStr` (`F j, Y`) and `timeVotedStr` (`g:i:s a T`). |
| `User::recordVote(const string& filename, unsigned int nextId)` | Rejects if `!alreadyVoted || nextId == 0`. Ensures leading `'\n'` if non-empty file lacks trailing newline, writes `nextId|date|time|epoch|fullName|party\n`, verifies stream state after write, `flush()`, and `close()`, and assigns `id = nextId` only on verified success. |
| `User::formatTimestamp(long epoch, string& outDate, string& outTime)` | Formats `epoch` into `F j, Y` and `g:i:s a T` consistently for both `User::castVote()` and `logSecurityEvent()`. |
| `trim(text, charsToTrim)` / `toLowerStr(text)` / `readLine(prompt, text)` | Reusable string and safe input helpers (`readLine` returns `false` on EOF). |
| `isValidNamePart(part, minLen, maxLen)` / `isValidFullName(first, last)` | Enforces `A–Z`, `a–z`, `-`, part lengths (`2–20`, `2–40`), and joined `fullName <= 60`. |
| `loadVoteRecordsFile(filename, users)` / `isMalformedFile(...)` | Single-pass load and strict 6-field validation (`ENOENT` = empty first run; unreadable/blank-line/malformed/duplicate-in-file/suspect-party/overflow throws `MalformedFileException`). |
| `logSecurityEvent(logFilename, incidentType, details)` | Scans existing `security_log.txt` for max `EID` (starts at `1`), ensures newline-safe append, and writes `EID|date|time|epoch|type|details\n`. |
| `hasVoted(users, fullName)` | Case-insensitive search across cached `const vector<User>& users`. |
| `declareWinner(users)` | Uses cached `const vector<User>& users` only; declares majority winner or second-to-last tie-breaker by finding the final two ballots via `(voteEpoch, id)` with `users.size() >= 2` guard. |
| `displayAdminFileView(filename)` | Read-only display of `votes_recorded.txt` lines/state for `admin`. |
| `main()` | Executes welcome, `MAX_TRIES` (`3`) name/admin loops, single-pass `loadVoteRecordsFile`, role-based error handling, closed-election check, duplicate-vote check + logging, `MAX_TRIES` (`3`) ballot loop, `recordVote()`, cache sync, and winner check. |

## 🔄 Compact Algorithm

```text
INITIALIZE systemMessages = buildSystemMessages() (100-series + 500-series)
DISPLAY message 100 (welcome)

FOR attempt = 1 to MAX_TRIES (3)
    IF readLine(message 101, firstName) hits EOF
        DISPLAY message 154 (EOF) and EXIT
    TRIM " \t" from firstName
    IF toLowerStr(firstName) equals "admin"
        SET isAdmin = true, lastName = ""
        BREAK name loop
    IF isValidNamePart(firstName, 2, 20)
        SET firstNameAccepted = true
        BREAK name loop
    DISPLAY message 150 (invalid first name)
END FOR
IF not firstNameAccepted and not isAdmin
    DISPLAY message 152 (max tries) and EXIT

IF not isAdmin
    FOR attempt = 1 to MAX_TRIES (3)
        IF readLine(message 102, lastName) hits EOF
            DISPLAY message 154 (EOF) and EXIT
        TRIM " \t" from lastName
        IF isValidNamePart(lastName, 2, 40)
            SET lastNameAccepted = true
            BREAK name loop
        DISPLAY message 151 (invalid last name)
    END FOR
    IF not lastNameAccepted
        DISPLAY message 152 (max tries) and EXIT
    SET fullName = firstName + " " + lastName
    IF fullName.length() > MAX_FULL_NAME_LENGTH (60)
        DISPLAY message 153 (max 60 chars) and EXIT
END IF

CREATE currentUser(fullName)  // id=0, alreadyVoted=false, epoch=0
TRY
    loadVoteRecordsFile(VOTES_RECORD_FILENAME, users)
CATCH MalformedFileException ex
    CALL logSecurityEvent(SECURITY_LOG_FILENAME, ex.getIncidentType(), ex.what())
    IF isAdmin
        DISPLAY message 500 and "Malformed File Exception [code]: <msg 500-series> (details)"
        CALL displayAdminFileView(VOTES_RECORD_FILENAME)
    ELSE IF ex.getCode() == 505
        DISPLAY message 159 (overflow / irregularities closed)
    ELSE
        DISPLAY message 158 (vague file problem)
    EXIT (error status)
END TRY

IF isAdmin
    DISPLAY message 500
    CALL displayAdminFileView(VOTES_RECORD_FILENAME)
    DISPLAY message 107 (admin closing) and EXIT
END IF

IF users.size() == VOTER_BASE_TOTAL (4)
    DISPLAY message 104 (election has ended)  // do not security-log
    CALL declareWinner(users)
    DISPLAY message 106 (thank-you / closing) and EXIT
END IF

IF hasVoted(users, fullName)
    CALL logSecurityEvent(SECURITY_LOG_FILENAME, "DUPLICATE_VOTE_ATTEMPT", ...)
    DISPLAY message 155 (polite duplicate) and EXIT
END IF

FOR attempt = 1 to MAX_TRIES (3)
    IF readLine(message 103, choiceInput) hits EOF
        DISPLAY message 154 (EOF) and EXIT
    TRIM " \t" from choiceInput
    IF choiceInput.length() == 1 AND currentUser.castVote(choiceInput[0])
        SET ballotAccepted = true
        BREAK ballot loop
    DISPLAY message 156 (invalid ballot)
END FOR
IF not ballotAccepted
    DISPLAY message 152 (max tries) and EXIT

SET nextId = users.size() + 1
IF not currentUser.recordVote(VOTES_RECORD_FILENAME, nextId)
    CALL logSecurityEvent(SECURITY_LOG_FILENAME, "WRITE_FAILURE", ...)
    DISPLAY message 157 (write failed; not counted/cached) and EXIT (error status)
END IF

APPEND currentUser to cached users vector

IF users.size() == VOTER_BASE_TOTAL (4)
    DISPLAY message 104 (election has ended)
    CALL declareWinner(users)
ELSE
    DISPLAY message 105 (vote recorded, election open)
END IF

DISPLAY message 106 (thank-you / closing)
END