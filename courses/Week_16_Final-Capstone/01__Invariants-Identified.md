# 01 — Invariants Identified

## What Is an Invariant?

An invariant is a condition that must remain true in a particular part of the program. In beginner-friendly terms, it is a rule that the program tries to preserve so it does not store, count, or display information in an invalid state.

The simulator has two kinds of data to protect: **objects in memory**, such as `User` records and the `users` vector, and **text files on disk**, such as `votes_recorded.txt` and `security_log.txt`. The invariants below describe the conditions that guard both kinds of data.

## 1. `User` Before Voting

**Invariant:** A new `User` has `id == 0`, `alreadyVoted == false`, an empty party, and no vote timestamp.

**Why it is invariant:** `User::User(const std::string&)` creates a current-voter object before the ballot is accepted. A zero ID means the voter has not yet been saved, `alreadyVoted == false` means no ballot has been cast, and the empty party/timestamp fields show that the vote is incomplete. This prevents an unsaved object from looking like an established vote.

**Protected by:** `User` constructors and `User::castVote()`.

**C++ detail:** Private member variables can only be changed through the class's methods, although the public getters remain available for reading state.

## 2. `alreadyVoted` Means a Valid Cast

**Invariant:** If `alreadyVoted == true`, `party` must be exactly `"Elves"` or `"Dwarves"`, and `voteEpoch`, `dateVotedStr`, and `timeVotedStr` must be set.

**Why it is invariant:** `castVote()` returns success only after one of the two valid ballot characters is accepted and the timestamp fields are formatted. It immediately returns `false` if the voter already voted or the choice is invalid. Therefore, a successfully cast `User` has both a valid party and complete vote metadata.

**Protected by:** `User::castVote()` and the private `party`, `alreadyVoted`, and timestamp fields.

**C++ detail:** The implementation checks `A/a` and `B/b`; it does not accept arbitrary strings or add extra party values.

## 3. Historical Records Represent Successful Votes

**Invariant:** A `User` loaded from `votes_recorded.txt` has `alreadyVoted == true`, a valid party, a parsed record ID, and stored timestamp/epoch data.

**Why it is invariant:** The historical-record constructor is used only after `isMalformedFile()` validates the vote record and `loadVoteRecordsFile()` creates the `User` objects. Invalid records are rejected rather than partially loaded.

**Protected by:** the historical `User` constructor, `isMalformedFile()`, and `loadVoteRecordsFile()`.

## 4. Vote ID Is Assigned Only After Persistence

**Invariant:** `User::id` remains `0` until `recordVote()` writes, flushes, and closes the file successfully; on success, `id` becomes `nextId`.

**Why it is invariant:** Counting or assigning an ID before disk I/O could make an unsaved vote appear saved. `recordVote()` returns `false` for a write, flush, or close failure and changes `id` only after all stream checks pass.

**Protected by:** `User::recordVote()` and `Main.cpp`.

**C++ detail:** `id = nextId` is placed after `out.flush()`, `out.close()`, and `out.fail()` checks, not near the beginning of the function.

## 5. Cache Changes Only After a Successful Save

**Invariant:** The `users` vector changes only after `recordVote()` succeeds.

**Why it is invariant:** A vote must exist in the persistent file before it participates in duplicate prevention or election totals. `Main.cpp` calls `users.push_back(currentVoter)` only after `recordVote()` returns `true`.

**Protected by:** `recordVote()`, the post-save branch in `main()`, and R4 of the final blueprint.

**C++ detail:** The vector is a one-run cache for the successfully loaded and newly saved records.

## 6. Cache Size Cannot Exceed the Configured Voter Base

**Invariant:** Valid normal-flow cache size is from `0` through `VOTER_BASE_TOTAL`. A file containing more than `VOTER_BASE_TOTAL` records is rejected as overflow.

**Why it is invariant:** The configured closing threshold is `VOTER_BASE_TOTAL`, so retaining more records would violate the election's storage and threshold rules. The loader checks overflow before constructing the cache.

**Protected by:** `isMalformedFile()`, `loadVoteRecordsFile()`, `VOTER_BASE_TOTAL`, and the startup/post-save threshold checks.

**ELI-NOVICE example:** If `VOTER_BASE_TOTAL` is `4`, lines `1–4` can form a valid vote file. A fifth line causes overflow code `505`, even if the fifth record otherwise looks valid.

## 7. The Election Reaches a Stable Closed State

**Invariant:** Exactly `VOTER_BASE_TOTAL` valid loaded records means the election is already closed; it displays the final state and exits without prompting or logging a normal closure.

**Why it is invariant:** Closure is determined by the persisted vote count, not by a hard-coded number of prompts or successful saves in the current run.

**Protected by:** the startup check in `main()` and R5 of the final blueprint.

**C++ detail:** The post-save check uses `users.size() == VOTER_BASE_TOTAL`; startup uses `users.size() >= VOTER_BASE_TOTAL` as an overflow-safe defensive check after validation.

## 8. Vote IDs in a Loaded File Are Sequential

**Invariant:** Vote record IDs must match their one-based line positions: `1, 2, 3, ...`, and must not exceed `VOTER_BASE_TOTAL`.

**Why it is invariant:** The program assigns `nextId = users.size() + 1` for a new vote. A gap, repeat, or reorder would indicate modified or damaged data that the sequential append policy cannot safely accept.

**Protected by:** `isMalformedFile()` and `recordVote()`.

**C++ detail:** `ID == i + 1` is checked for every loaded line, where `i` is a zero-based vector/loop index.

## 9. Vote Parties Are Restricted

**Invariant:** Every valid party field is exactly `"Elves"` or `"Dwarves"`; casing variants are malformed.

**Why it is invariant:** These strings are the fixed party choices of this program. Accepting `"elves"` or `"Dwarves "` would make display and tally behavior inconsistent and could bypass the exact-party rule.

**Protected by:** `User::castVote()`, `isMalformedFile()`, and the party validation in R3/R6.

## 10. Duplicate Names Are Rejected Case-Insensitively

**Invariant:** No two valid records have the same full name, and an interactive voter cannot match an existing cached name regardless of letter case.

**Why it is invariant:** A case-insensitive full-name match represents the same duplicate-vote attempt in this model. It prevents a person using `Jane Doe`, `jANE dOE`, or similar capitalization from receiving another entry.

**Protected by:** `hasVoted()`, `isMalformedFile()`, and the duplicate check in `main()`.

**C++ detail:** Names are converted to a lowercase comparison form only for matching; the stored full name remains the original trimmed text.

## 11. Missing and Empty Vote Files Mean Zero Records

**Invariant:** A missing (`ENOENT`) or zero-byte `votes_recorded.txt` represents a valid first run with no voters.

**Why it is invariant:** The program must allow the first voter to create the file instead of treating every missing file as corruption. Other unreadable or malformed file states are distinct and invalid.

**Protected by:** `loadVoteRecordsFile()` and R6 of the final blueprint.

## 12. A Valid Vote File Has the Required Six Fields

**Invariant:** Each vote line has exactly six non-empty pipe-delimited fields:
`ID|date|time|epoch|name|party`.

**Why it is invariant:** Each field has a specific meaning. Missing fields, extra fields, blank fields, an invalid epoch, or a malformed party could otherwise make later parsing ambiguous.

**Protected by:** `isMalformedFile()`, `splitPipeFields()`, and `loadVoteRecordsFile()`.

**C++ detail:** Pipe-separated text is parsed as a `std::vector<std::string>` of fields. The count and fields are checked before record objects are created.

## 13. A Loaded Epoch Is Non-Negative

**Invariant:** Every loaded vote epoch is a decimal value that parses into a non-negative `long`.

**Why it is invariant:** Chronological ordering and timestamp-based tie logic require a numeric epoch. Negative values or nonnumeric text would make ordering undefined.

**Protected by:** `parseStrictNonNegativeLong()`, `isMalformedFile()`, and `loadVoteRecordsFile()`.

## 14. Name and Ballot Input Is Trimmed and Bounded

**Invariant:** Name and ballot processing starts with text trimmed of spaces and tabs, name parts stay within configured bounds, the full name stays at 61 characters or fewer, and each ballot is exactly one character.

**Why it is invariant:** Trimming and limits prevent layout whitespace or excessive text from changing the interpretation of a name or ballot. A ballot like `"a "` becomes `a`, while `"AB"` remains invalid.

**Protected by:** `trim()`, `isValidNamePart()`, `isValidFullName()`, and R1/R3.

**C++ detail:** Invalid input is retried up to `MAX_TRIES`, currently `3`; exhaustion exits the affected input path.

## 15. EOF Produces No Partial Vote

**Invariant:** If `readLine()` cannot read input at the first-name, last-name, or ballot prompt, the program displays EOF message `158` and exits without storing or counting a partial voter.

**Why it is invariant:** EOF means input is exhausted. Continuing with an empty string would turn missing input into a valid name or ballot.

**Protected by:** `readLine()` and EOF checks in `main()`.

## 16. Admin Mode Never Alters the Election Data

**Invariant:** `admin` at the first-name prompt skips the voter workflow and makes no vote-file, security-log, cache, or incident change.

**Why it is invariant:** The admin diagnostic feature is deliberately read-only. It is for inspecting the two files, not repairing or extending the election through the normal voter path.

**Protected by:** the first-name admin branch, `displayAdminFileView()`, and R8.

**C++ detail:** The admin branch returns from `main()` after the diagnostic view. It does not call `recordVote()` or `logSecurityEvent()`.

## 17. Security Log Events Use Increasing EIDs

**Invariant:** A new security-log event is assigned `EID = 1 + max parseable existing EID`.

**Why it is invariant:** Sequential event IDs make each appended incident distinguishable and make the log easier to trace. Blank lines and nonnumeric IDs are ignored when determining the next ID.

**Protected by:** `logSecurityEvent()` and the `EID|date|time|epoch|type|details` format.

**C++ detail:** The largest existing numeric ID is kept in `maxEid`; a log with no valid IDs starts at `1`.

## 18. Security Log Details Do Not Escape the Text Format

**Invariant:** The submitted implementation appends incident fields as pipe-delimited text, but it does not sanitize pipes or embedded line breaks in details.

**Why this is a limit rather than a complete invariant:** This is not a protection against malformed details. The program can keep producing a log line, but a caller or filename containing delimiters could make the line ambiguous. A robust implementation would validate or escape that text.

**Documented in:** R6/R9 policy details and the sample-data/test documentation.

## 19. System Messages Are Retrieved by Code

**Invariant:** `buildSystemMessages()` provides centralized message entries, and `getSystemMessage()` retrieves text associated with a code and audience.

**Why it is invariant:** Mixing prompts and status text throughout `main()` could make codes and text drift apart. The message table keeps one implementation location for the `100`/`150`-series voter text and `500`-series diagnostics.

**Protected by:** `SystemMessage`, `buildSystemMessages()`, and `getSystemMessage()`.

**C++ detail:** Each `SystemMessage` stores an integer code, a `MessageAudience`, and text; getters return that private state through const methods.

## 20. The Tie-Break Is Not a Working Invariant

**Invariant status:** **There is no fully verified tie-break invariant in the current submission.**

**Why this must be stated:** `declareWinner()` attempts a chronological tie rule using `(voteEpoch, ID)`, but `Main.cpp` marks the feature as nonfunctional. The reported T09 test expected Elves and observed Dwarves, so it does not demonstrate a correct tie outcome.

**Intended rule:** If a tie is corrected later, the earlier of the final two voters in chronological order should determine the winner. This is a design goal, not a current invariant guaranteed by the source.

## Summary by Data Area

| Area | Central invariant |
|---|---|
| `User` state | `alreadyVoted` and party/timestamp fields describe only a valid cast |
| Persistence | No cache or ID update until the vote file write succeeds |
| Vote cache | Loaded once, unique, sequential, and limited to `VOTER_BASE_TOTAL` |
| Input | Trim, validate, and retry; EOF never creates a partial vote |
| Files | Missing/empty is first-run state; malformed/overflow is rejected |
| Admin | Diagnostics are read-only |
| Security log | New events receive a sequential EID |
| Tie handling | Attempted behavior exists, but no verified invariant is claimed |

## Source Trace

- [User.h](01_source/User.h) and [User.cpp](01_source/User.cpp) — `User` state and persistence invariant.
- [ElectionUtils.h](01_source/ElectionUtils.h) and [ElectionUtils.cpp](01_source/ElectionUtils.cpp) — validation, cache loading, duplicate checks, logging, and winner flow.
- [SystemMessage.h](01_source/SystemMessage.h) and [SystemMessage.cpp](01_source/SystemMessage.cpp) — centralized messages and exceptions.
- [Constants.h](01_source/Constants.h) — configured limits and filenames.
- [Main.cpp](01_source/Main.cpp) — retry, EOF, threshold, save-before-count, duplicate, and admin control flow.
- [Blueprint Final](00_blueprint/03__Blueprint__Final.md) — R1–R9 and policy alignment.
- [Test evidence](03_tests/Eric-Hepperle-CIS-251-Warren__WK-16-Assmt-Capstone__Test-Evidence.gdoc.pdf) — reported test outcomes.
