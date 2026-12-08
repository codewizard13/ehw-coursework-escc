<!-- Custom stylesheet -->
<link rel="stylesheet" href="../../_css/main.css">

<!-- Site logo -->
![Site Logo](/_pix/logos/logo-ehw-kb-h32.png)

> [🏚️ README](../../../README.md) | [📁 Courses](../../index.md) | [📚 Vocabulary](../../Vocabulary.md) | [🗓️ Assignments Schedule](../Assignments_Schedule.md) | [🔖 Bookmark](#bookmark)

# 🗳️ Algorithmic Blueprint v2: Simple Election Simulator

> --- --- ---
> - **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
> - **Assignment:** Week 16 — Capstone: The Object-Oriented Logic & Architecture Challenge
> - **Author:** Eric L. Hepperle
> - **Program:** FINAL-CAPSTONE: Simple Election Simulator
> - **Blueprint date:** 2026-12-07
> --- --- ---

## 🎯 Problem Statement

This project models a console election in which voters choose between
`"Elves"` and `"Dwarves"`. The program trims voter input, strictly validates
name characters and lengths, and uses configurable `MAX_TRIES` retry loops
for voter name parts and ballot choices. During normal operation it loads and
validates `votes_recorded.txt` once into an in-memory `vector<User>` and uses
that cache for case-insensitive duplicate-vote prevention, vote counting,
sequential `ID` tracking, and winner calculation. A vote is appended only
after a newline-safe write is verified; the election declares a majority
winner or applies its defined tie-breaker at the vote threshold. File
integrity/security incidents are logged to `security_log.txt`. Errors and
status messages are retrieved from a centralized `SystemMessage` dictionary:
regular voters receive vague `100`-series messages, while `admin` receives
exception-based `500`-series diagnostics and read-only file inspection. The
real-world organization and its voting context are optional and may be
supplied by the student.

## ⚖️ Rules and Decisions

| ID | Rule | Valid example | Invalid example / outcome |
|---|---|---|---|
| R1 | Prompt for `firstName` and `lastName` separately, trim `" \t"` with the reusable `trim(text, charsToTrim)` helper, and allow only `A–Z`, `a–z`, and `-`. The trimmed first name is 2–20 characters, the last name 2–40, and their joined `fullName` is at most 60 characters. Retry invalid parts up to `MAX_TRIES`; stop cleanly when exhausted. | `Jane`, `Doe`; surrounding spaces/tabs are removed before validation | `J`, `Mary Jane`, `O'Neil`, digits, `|`, controls, overlong parts, or full name over 60; retry then stop |
| R2 | Compare `fullName` case-insensitively against cached `users`. On a healthy file, an interactive duplicate receives a polite `100`-series message and is stopped before the ballot and without a write. Duplicate names already in the file are an integrity/tampering error: log the incident, stop, and use role-based error handling. | `jANE dOE` is blocked if `Jane Doe` is cached | Duplicate names found during load are not treated as an ordinary interactive duplicate |
| R3 | Trim ballot input with `trim(choice, " \t")`; exactly one character is required: `A`/`a` means `"Elves"` and `B`/`b` means `"Dwarves"`. Retry invalid, empty, or multi-character input up to `MAX_TRIES`; then stop cleanly. | `" a "` selects `"Elves"` | `C`, empty input, or `AB`; retry then stop |
| R4 | Count a vote only if `recordVote()` succeeds. Append safely to a non-empty file even when its last byte is not `'\n'`; terminate every new record with `'\n'`; verify stream state after writing, after `flush()`, and after `close()`. Add the voter to cached `users` only after verified success. | Verified append followed by an in-memory cache append | Failed write: display dictionary error, do not count, do not cache, and do not call `declareWinner()` |
| R5 | `VOTER_BASE_TOTAL` is exactly `4`. At startup, `>= 5` valid records is overflow/integrity error; exactly `4` is a normal closed election and triggers results without a security log. Following a successful vote, exactly `4` triggers winner calculation; fewer than `4` leaves the election open. | Four valid records: display results and close | Five or more: log and reject; fewer than four after a vote: no winner |
| R6 | A missing or zero-byte vote file is a valid empty first run. Unreadable files and malformed records are errors. Strip trailing `'\r'` from each input line; an internal blank or whitespace-only line is malformed. Each record must satisfy the strict six-field format and validation policy below. | Missing file loads zero records; CRLF line ending is normalized | Blank internal line, invalid field, malformed delimiter count, or unexpected party casing |
| R7 | If tied, the party of the second-to-last voter wins—among the final two votes, the earlier ballot breaks the tie (using `ID` if epochs match). The file is sequential append-only, so `ID` is insertion order. Guard access with `users.size() >= 2`. | At a 2–2 tie, the earlier of the final two votes determines the winner | Indexing the second-to-last record without the size guard |
| R8 | Entering trimmed `"admin"` at the `firstName` prompt immediately enters read-only diagnostic mode: skip last name and ballot, consume no voter slot, and never modify `votes_recorded.txt`. On a healthy or empty file display its read-only contents/summary. On file load, integrity, or overflow errors log the incident; `admin` gets a caught exception, `500`-series detail, and read-only dump, while regular voters receive only a vague `100`-series message. | `admin` at the first-name prompt displays file view then exits | Admin mode must never cast, append, or otherwise alter the vote file |
| R9 | If `readLine()` encounters EOF at first name, last name, or ballot, exit cleanly without a partial vote. Use the centralized dictionary: regular voter gets the `100`-series restart message; admin context gets a `500`-series message identifying the input stage. | EOF is handled and the program closes | Treating EOF as an empty name or ballot and continuing |

### Policy Notes

- **Trimming and name validation:** Apply `trim(text, charsToTrim)` using
  `" \t"` before validating each entered name and ballot choice. Name parts
  permit only uppercase letters, lowercase letters, and hyphen; no internal
  spaces, pipe characters, digits, other punctuation, or control characters.
  Check each part's bounds and then the joined full-name limit.
- **Record format:** Each persisted vote is one pipe-delimited line in the
  exact order `ID|date|time|epoch|name|party`. There must be exactly five
  `|` characters and six non-empty fields. Every written line ends in `'\n'`.
- **Malformed records:** `ID` contains digits only and is an `unsigned int`
  from `1` through `2 * VOTER_BASE_TOTAL` (`1–8`); `0` is reserved for an
  unsaved in-memory `User`. IDs must be unique and sequential by file order,
  beginning with `1`; this preserves insertion order and rejects duplicate
  or reordered IDs. `date` and `time` are non-empty and contain no `|`.
  `epoch` contains digits only
  and is a valid non-negative `long`. `name` must be a valid full name
  (first part 2–20, last part 2–40, joined length no more than 60, allowed
  letters/hyphen only) and must not duplicate a name already loaded from this
  file, ignoring case. `party` must exactly match `"Elves"` or `"Dwarves"`;
  casing variants such as `"ELVES"`, `"elves"`, `"eLves"`, `"eLVEs"`, and
  `"dwarves"`, as well as unknown values, are malformed and suspected manual
  tampering.
- **Line endings and empty lines:** Strip trailing `'\r'` from each line
  using `trim(line, "\r")`, so Windows `\r\n` does not contaminate `party`.
  A normal trailing `'\n'` at EOF is handled by `getline()`. An unexpected
  blank or whitespace-only line inside the file is malformed.
- **File state and role handling:** Missing and zero-byte files both mean
  zero valid records. Unreadable or malformed files are logged to
  `security_log.txt` and are not used to accept a vote. On file load,
  integrity, duplicate-in-file, or overflow errors, regular voters see only
  the vague `100`-series dictionary message. Admin diagnostic mode throws
  and catches an exception, displays a `500`-series diagnostic in the form
  `Malformed File Exception [<code_int>]: <Error description>`, and displays
  the vote file read-only. No diagnostic details are exposed to regular
  voters.
- **Vote threshold:** A valid count of `VOTER_BASE_TOTAL + 1` or more
  (for example, `>= 5`) logs `"total votes recorded exceeds voter base"` to
  `security_log.txt` and stops before a ballot. Regular voters receive the
  `100`-series irregularities/closed message, for example: `"Sorry, we found
  irregularities with the vote record. Voting is closed while we sort this
  out. Please try again later."` Admin receives the relevant `500`-series
  diagnostic and read-only file view. Exactly four valid records is a normal
  closed state, is not logged as an incident, and displays an
  `"the election has ended"`-style dictionary message and election results.
- **Append safety and write verification:** Before appending to an existing
  non-empty vote file, inspect whether the existing file ends with `'\n'`.
  If it does not, write a leading `'\n'` before the new record, preventing
  concatenation. Always terminate the record with `'\n'`. Check stream state
  after writing and again after `flush()` and `close()`. A failed write is
  not a vote: show the dictionary error, do not add `currentUser` to
  `users`, do not count the vote, and do not run `declareWinner()`. On
  success, append `currentUser` to the cached vector without re-reading the
  file.
- **Tie-break and insertion order:** A tied election is resolved by the party
  of the second-to-last voter, meaning the earlier of the final two ballots.
  Compare `voteEpoch` to determine which of the final two is earlier; if
  their epochs match, the smaller sequential `ID` is earlier. Since the file
  is append-only and IDs are sequential, `ID` provides deterministic true
  insertion order. Check `users.size() >= 2` before indexing.
- **Centralized messages:** All user-facing and admin-facing error/status
  messages, including welcome, election status, thank-you, and closing
  messages, are entries in one `vector<SystemMessage>` dictionary. Codes are
  standard decimal `int` values: `100`–`199` are vague, polite, non-technical
  voter messages; `500`–`599` are admin exception/diagnostic messages. Do
  not encode codes as zero-prefixed integer literals: in C++, integer
  literals beginning with `0` (such as `000`, `001`, `008`, and `009`) are
  parsed as octal (base 8), so `008` and `009` fail compilation. Use decimal
  values such as `100` and `502`.
- **Class and enum style:** Use `class`, not plain `struct`, for custom
  structured entities `User` and `SystemMessage`; `struct class` is not a
  valid C++ keyword pair. `struct` and `class` share type-scope rules, but
  `class` defaults members to `private`. Use scoped `enum class` for
  `MessageAudience` (`Voter`, `Admin`); scoped enumerators prevent constant
  name collisions. Use `PascalCase` for class and enum type names and
  descriptive `camelCase` for variables, parameters, and strings
  (`firstName`, `lastName`, `fullName`, `errorTable`, `currentUser`), not
  Hungarian type prefixes such as `strFruits`.
- **Prime Directive:** Load and validate `votes_recorded.txt` once per run
  during normal operation. The resulting `users` vector is the sole source
  for `hasVoted`, the current count (`users.size()`), and `declareWinner`.
  Retire `getTotalVotes()` as a separate disk-reading pass. Only after an
  actual successful file write does the in-memory cache change: append
  `currentUser` to `users`.

## 🧱 Data Dictionary and Design Choice

A **data dictionary** is a quick reference that explains the data a program
uses. Each row identifies a value's **type**, **valid range or values**,
**purpose**, and whether it is **persistent** (saved beyond the current run).

| Name | Type | Valid range / values | Purpose | Persistent? |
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
| `firstName` | `string` | Trimmed (`" \t"`); 2–20 characters; `A–Z`, `a–z`, `-` only (no spaces or `\|`) | Collect and validate voter first name (or `"admin"` trigger) | No |
| `lastName` | `string` | Trimmed (`" \t"`); 2–40 characters; `A–Z`, `a–z`, `-` only (no spaces or `\|`) | Collect and validate voter last name | No |
| `fullName` | `string` | Valid `firstName` + `" "` + `lastName`; maximum 60 characters | Voter identity and case-insensitive duplicate checking | Yes, in vote record |
| `party` | `string` | `""` pre-vote; strictly `"Elves"` or `"Dwarves"` after valid vote | Stores voter's selected party | Yes, in vote record |
| `alreadyVoted` | `bool` | `false` pre-vote; `true` after `castVote()` or file load | Enforces `User` lifecycle state transitions | Derived on load |
| `voteEpoch` | `long` | `0` before vote; non-negative Unix timestamp after vote | Supplies chronological time-order for tie-breaking | Yes, in vote record |
| `dateVotedStr` | `string` | `""` before vote; non-empty formatted date string (no `\|`) after vote | Human-readable vote date | Yes, in vote record |
| `timeVotedStr` | `string` | `""` before vote; non-empty formatted time string (no `\|`) after vote | Human-readable vote time | Yes, in vote record |
| `users` | `vector<User>` | `0` to `VOTER_BASE_TOTAL` valid `User` records during normal operation | Single-load in-memory cache for duplicate checks, count, and winner tally | No; cached from file |
| `systemMessages` | `vector<SystemMessage>` | Centralized `100`-series (Voter) and `500`-series (Admin) entries | Single-source-of-truth message/error lookup table | No |

The documented design uses one pipe-delimited record per vote:
`ID|date|time|epoch|name|party`. This keeps voter and party data together in
`votes_recorded.txt`; the strict field and integrity policies above define
how records are parsed and rejected. Valid records are loaded once into
`users`; subsequent duplicate checks, vote counts, and winner calculations
use that cache. The fixed record filename is `votes_recorded.txt`, and
security/integrity incidents are appended to `security_log.txt`.

## 🏛️ Class and Function Responsibilities

| Unit | Responsibility |
|---|---|
| `User` (`class`) | Encapsulates `id` (`unsigned int`), `fullName` (`string`), `party` (`string`), `alreadyVoted` (`bool`), `voteEpoch` (`long`), `dateVotedStr` (`string`), and `timeVotedStr` (`string`). A newly constructed, pre-vote user has `id = 0`, `alreadyVoted = false`, `party = ""`, `voteEpoch = 0`, `dateVotedStr = ""`, and `timeVotedStr = ""`. After voting, `alreadyVoted = true`, party is `"Elves"` or `"Dwarves"`, `voteEpoch > 0`, and date/time strings are set; when persisted, `id` is assigned in range `1` to `2 * VOTER_BASE_TOTAL`. |
| `User` loader constructor or reconstruction helper | Accepts persisted `(id, date, time, epoch, fullName, party)` from `votes_recorded.txt` and constructs the historical record with `alreadyVoted = true`. It preserves historical timestamps; `castVote()` must not overwrite them. |
| `User::castVote(char choice)` | Rejects an already-voted user to prevent double-casting inside retry loops. Otherwise accepts `A`/`a` or `B`/`b`, sets party and `alreadyVoted = true`, and sets `voteEpoch`, `dateVotedStr`, and `timeVotedStr`. |
| `User::recordVote(const string& filename, unsigned int nextId)` | Rejects the call if `alreadyVoted` is false. Sets `id = nextId`, ensures newline-safe append to an existing non-empty file, writes `ID|date|time|epoch|name|party\n`, and checks stream state (`!outFile.fail()` / `outFile.good()`) after writing, after `flush()`, and after `close()`. Reports success only if these checks pass. |
| `SystemMessage` (`class`) | Encapsulates `code` (`int`), `audience` (`MessageAudience`), and `message` (`string`). |
| `MessageAudience` (`enum class`) | Scoped audience values `Voter` and `Admin`, keeping message roles explicit and avoiding unscoped constant-name collisions. |
| Central message dictionary builder | Creates the single `vector<SystemMessage>` `systemMessages` containing reusable `100`–`199` voter messages and `500`–`599` admin diagnostic messages. No one-off hardcoded error/status messages are used. |
| `getSystemMessage(const vector<SystemMessage>& table, int code)` | Looks up a centralized message by code (or uses a role-aware retrieval form) and returns the appropriate dictionary entry for display. |
| `trim(const string& text, const string& charsToTrim = " \t")` | Returns a trimmed string using `find_first_not_of`, `find_last_not_of`, and `substr`; handles all-whitespace input safely. |
| `readLine(const string& prompt, string& text)` | Displays the prompt, reads one line using `getline`, passes the result through `string& text`, and returns `false` on EOF. |
| `isValidNamePart(const string& part, int minLen, int maxLen)` | Requires the supplied length bounds and only `A–Z`, `a–z`, or `-`. Call with 2–20 for first name and 2–40 for last name. |
| `isValidFullName(const string& first, const string& last)` | Enforces valid first and last name parts and `fullName` length at most 60 for `first + " " + last`. |
| `isMalformedFile(const string& filename, const vector<SystemMessage>& messages, int& outErrorCode, string& outAdminDetail)` | Or the equivalent validation integrated into `loadVoteRecordsFile`. Distinguishes missing/zero-byte empty files from unreadable files; validates exactly five `|` delimiters and six non-empty fields, ID, date/time, epoch, valid name, duplicate-in-file names, strict exact-case party, and overflow. Supplies a `500`-series diagnostic detail for admin and enables a vague `100`-series message for regular voters. |
| `loadVoteRecordsFile(const string& filename, vector<User>& users, ...)` | Replaces `loadUsers`. Receives filename by `const string&` and cache by `vector<User>&`; loads and validates the file once. Missing or zero-byte file yields empty `users`; unreadable, malformed, duplicate-in-file, or `>= VOTER_BASE_TOTAL + 1` overflow state signals an error. |
| `logSecurityEvent(const string& logFilename, const string& details)` | Appends a timestamped security event and details to `SECURITY_LOG_FILENAME` (`"security_log.txt"`), including malformed/tampered file and vote-overflow incidents. |
| `hasVoted(const vector<User>& users, const string& fullName)` | Searches the cached collection through const references and compares full names case-insensitively. |
| `declareWinner(const vector<User>& users)` | Uses only cached `const vector<User>& users` and never rereads disk. Tallies `"Elves"` and `"Dwarves"`; a majority wins. For a tie, the second-to-last voter wins, ordering the final two by `voteEpoch` and then `id`, with a `users.size() >= 2` boundary guard. |
| `displayAdminFileView(const string& filename)` | Displays a read-only contents/summary view of `votes_recorded.txt` for admin mode; does not change it. |
| `getTotalVotes()` | Retired. Do not implement as a separate file-reading pass; use `users.size()` from the single-load cache. |
| `main()` | Initializes messages, welcomes the user, handles first-name/admin and remaining input, loads records once, routes errors by role, checks closed/duplicate state, obtains ballot, records and caches a successful vote, then performs the threshold winner check and closes. |

**Intended class invariants:** A newly constructed `User` has the pre-vote
defaults listed above. After a successful `castVote()`, `alreadyVoted` is
true, `party` is one of the two exact party strings, and timestamp fields
are set. Loading a persisted record marks it already voted while preserving
its stored timestamp values. A record is not added to the cache or counted
until `recordVote()` succeeds.

**Reference and type conventions:** Use `const string&` and
`const vector<User>&` for input-only data, and non-const references such as
`string&`, `vector<User>&`, and output parameters only when a function must
update the caller's value. Custom entity types use `class`; audience values
use `enum class`.

## 🔄 Compact Algorithm

```text
INITIALIZE centralized systemMessages dictionary
    Include 100-series voter messages and 500-series admin diagnostics
DISPLAY welcome message

FOR firstName input attempt from 1 through MAX_TRIES
    PROMPT & READ firstName with readLine
    IF readLine encounters EOF
        DISPLAY centralized 100-series EOF message
        EXIT cleanly
    TRIM " \t" from firstName
    IF firstName equals "admin"
        SET isAdmin = true
        EXIT name-input loop immediately
    IF firstName is valid (2–20 characters; A–Z, a–z, or - only)
        ACCEPT firstName and EXIT name-input loop
    DISPLAY centralized validation message
END FOR
IF no valid firstName was accepted and isAdmin is false
    DISPLAY centralized failure message
    EXIT

IF isAdmin is false
    FOR lastName input attempt from 1 through MAX_TRIES
        PROMPT & READ lastName with readLine
        IF readLine encounters EOF
            DISPLAY centralized 100-series EOF message
            EXIT cleanly
        TRIM " \t" from lastName
        IF lastName is valid (2–40 characters; A–Z, a–z, or - only)
            ACCEPT lastName and EXIT name-input loop
        DISPLAY centralized validation message
    END FOR
    IF no valid lastName was accepted
        DISPLAY centralized failure message
        EXIT
    JOIN fullName = firstName + " " + lastName
    IF fullName length exceeds MAX_FULL_NAME_LENGTH (60)
        DISPLAY 100-series full-name maximum message
            (for example, "Sorry, but names can only be max 60 characters long.")
        EXIT
    CREATE currentUser(fullName)
        Defaults: id = 0, alreadyVoted = false, party/date/time empty,
        voteEpoch = 0
END IF

TRY single-pass loadVoteRecordsFile(votesRecordFilename, users)
    Treat missing or zero-byte file as empty users
    Validate strict record format and detect duplicate names in file
    Check for users.size() >= VOTER_BASE_TOTAL + 1 overflow
CATCH load, integrity, duplicate-in-file, or overflow error
    CALL logSecurityEvent(SECURITY_LOG_FILENAME, detailedReason)
        Include relevant details such as
        "total votes recorded exceeds voter base", malformed record,
        or suspect party casing
    IF isAdmin
        THROW/CATCH and DISPLAY 500-series
            "Malformed File Exception [code]: description"
        CALL displayAdminFileView(votesRecordFilename) read-only
    ELSE
        DISPLAY vague 100-series dictionary message only
    STOP
END TRY

IF isAdmin
    CALL displayAdminFileView(votesRecordFilename) read-only
    DISPLAY closing message
    EXIT without voting
END IF

IF users.size() == VOTER_BASE_TOTAL
    DISPLAY dictionary message that the election has ended
        Do not log this normal closed state to security_log.txt
    CALL declareWinner(users)
    DISPLAY election results
    DISPLAY thank-you / closing message
    EXIT
END IF

IF hasVoted(users, fullName) is true
    DISPLAY polite 100-series duplicate-voter dictionary message
    EXIT without ballot or file write
END IF

DISPLAY A/B ballot: A/a = Elves; B/b = Dwarves
FOR ballot attempt from 1 through MAX_TRIES
    READ choice using readLine
    IF readLine encounters EOF
        DISPLAY centralized 100-series EOF message
        EXIT cleanly without recording a partial vote
    TRIM " \t" from choice
    IF choice length equals 1 AND currentUser.castVote(choice[0]) succeeds
        ACCEPT ballot and EXIT ballot loop
    DISPLAY centralized invalid-ballot dictionary message
END FOR
IF no valid ballot was accepted
    DISPLAY centralized failure dictionary message
    EXIT

SET nextId = users.size() + 1
IF currentUser.recordVote(votesRecordFilename, nextId) fails
    Include newline-safe append and stream checks after writing,
        flush(), and close()
    DISPLAY 100-series write-error dictionary message
    Do not append currentUser to users
    Do not count vote and do not call declareWinner()
    EXIT
APPEND currentUser to cached users vector in memory

IF users.size() == VOTER_BASE_TOTAL
    END the election
    IF Elves count equals Dwarves count
        GUARD users.size() >= 2
        The earlier of the final two ballots wins:
            compare voteEpoch; if epochs match, compare ID
    OTHERWISE
        The party with the most votes wins
    DECLARE WINNER and OUTPUT ELECTION RESULTS
OTHERWISE
    Election remains open; do not declare a winner
DISPLAY thank-you-for-voting and closing message
END
```

The normal operation performs one load and validation pass before any ballot.
After a successful append, the cache is synchronized by appending
`currentUser`; it is not reread from disk. For name parts and ballot choices,
`MAX_TRIES` is the configured maximum number of attempts. EOF at any input
stage exits without recording a partial vote; the user-facing message comes
from the centralized dictionary, with admin diagnostics identifying the
input stage when applicable.

## 🧪 Hand Predictions to Complete Before Testing

These are prompts for the student's own trace, not claimed test observations.

- **Ordinary case:** Trace the first valid voter with a missing vote file.
  Record the expected path through the functions and resulting file line:
  `____________________________________________________________`
- **Boundary/failure case:** Trace a ballot containing `AB` or a failed file
  write. State where execution stops and whether the count changes:
  `____________________________________________________________`

## 📝 Student Design and AI Evidence

Complete these with actual decisions, prompts, responses, and reasoning. Do
not invent past design history, test observations, or AI interactions.

### Design Records

Record at least three decisions using this template:

```text
Decision ID: D__
Problem or ambiguity: ____
Option A / Option B: ____ / ____
My choice and reason: ____
Course concept / week: ____
Risk or trade-off: ____
Test that will prove this decision works: ____
```

### AI Assistance Evidence

- **Significant prompt/response excerpts:** Add at least five genuine excerpts
  and explain what each contributed.
- **Accepted suggestion:** Quote or summarize one actual suggestion and why
  you accepted it: `________________________________________________`
- **Rejected suggestion:** Quote or summarize one actual suggestion and why
  you rejected it: `________________________________________________`
- Independently calculate expected test results; do not ask AI to create
  reflection, decision history, or test observations.
