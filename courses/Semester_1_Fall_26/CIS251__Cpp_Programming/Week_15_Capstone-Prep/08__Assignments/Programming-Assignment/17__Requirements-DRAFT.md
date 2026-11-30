# 📋 Requirements Document v2.1: Simple Election Simulator

Your compile skeleton is the source of truth. I used Blueprint v1 only where the skeleton is silent. The structure follows the Tutor's order: inputs, outputs, stored data, classes, operations, file behavior, and error cases . Items marked ⚠️ are open decisions. Items marked 🔧 are proposals I made that you haven't coded yet. [11](11__Blueprint_v1.md)

**Course:** ESCC CIS-251, Week 15 capstone prep. **Author:** Eric L. Hepperle. **Date:** 2026-11-29.

## 🎯 1. Problem, Rules, Success Criteria

**Problem.** A small election office needs a console program. Each registered voter votes once for one of two candidates. Counts stay private until the voter total is reached, and then the program declares a winner. Doing this by hand makes duplicate votes and counting errors easy to miss. [11](11__Blueprint_v1.md)

| ID | Rule | Skeleton status |
|---|---|---|
| R1 | One vote per person. Names match case-insensitively. | `hasVoted` is a stub |
| R2 | The name is two words (First Last) with one space, and at most 250 characters. ⚠️ | `isValidName` is a stub |
| R3 | The ballot choice must be exactly A or B, in either case. | The `char` read accepts "AB", and `castVote` returns `true` on bad input |
| R4 | Voters never see how many are registered or how many have voted. | Honored |
| R5 | A vote counts only if its line is written to the data file. | `recordVote` is a stub |
| R6 | Tie-break rule. ⚠️ | `declareWinner` is a stub |
| R7 | 🔧 After `MAX_TRIES` failed attempts at the name or the choice, lock the user out with no file changes. | The skeleton exits on the first failure |

⚠️ **R2, name rule.** The skeleton's prompt and TODO say two words. Blueprint v1 said exactly three words, each at least 2 characters, with no `|`  [11](11__Blueprint_v1.md). Pick one. If you keep two words, "Abe Vagoda" becomes valid. Keep banning `|` if it is your field delimiter, because a `|` in a name would corrupt a record.

⚠️ **R6, tie rule.** Your TODO says the second-to-last voter's party wins. Blueprint v1 says the last voter's party loses. These can disagree, because the second-to-last voter may belong to either party. Your TODO also says elves win when `elves < dwarves`, which looks like a typo. Write one tie rule with one worked example. [11](11__Blueprint_v1.md)

**Success criteria** (adapted from v1 ) [11](11__Blueprint_v1.md)
- Every invalid name or choice is rejected with a message and no crash.
- Every duplicate voter is rejected.
- Elf votes plus Dwarf votes equals the number of lines in the data file.
- The two percentages add up to 100.00, give or take 0.01.
- Missing, malformed, or unwritable files give a message, not a crash.

## 🧮 2. Data, Constants, Files

**Constants and globals**

| Name | Value | Status |
|---|---|---|
| `VOTER_BASE_TTL` | 4 (hidden from voters, a testing value) | In skeleton |
| `votesRecordFilename` | `"votes_recorded.txt"` | In skeleton. Make it `const` |
| `MAX_TRIES` | 4 (first try plus 3 retries), shared by both loops | 🔧 Add |
| `MAX_NAME_LEN` | 250 | 🔧 Add |

**User data dictionary**

| Field | Type | Purpose | Saved? |
|---|---|---|---|
| `fullName` | string | The voter's name, valid per R2 | Yes |
| `party` | string | `"Elves"` or `"Dwarves"` | Yes |
| `alreadyVoted` | bool | Starts `false`. Set `true` by `castVote` | In class only. A line in the file means "yes" |
| `voteEpoch` | `long` (🔧 initialize it, or use `time_t`) | The authoritative vote time | Yes |
| `dateVotedStr` | string | Display date | Yes |
| `timeVotedStr` | string | Display time | Yes |

Not saved: the tries counter, the ballot character, and percentages.

**File format** 🔧 (inferred, because `recordVote` is still a TODO). `votes_recorded.txt` has one record per line, with fields joined by `" | "`: date | time | epoch | name | party. This is the v1 layout mapped to your field names  [11](11__Blueprint_v1.md).

**File policies** (the course requires you to state these ) [CIS](CIS_251_AI_Studio_Capstone_Guide.pdf)
- A missing file means an empty list, as on a first run.
- A malformed line (wrong field count, or epoch not all digits) rejects the whole file, with an error message and no vote.
- A failed write gives an error, and the vote does not count.
- A results file that already exists is not overwritten 🔧.

## 🧱 3. Classes and Functions

**Class `User`**
- Private: `fullName`, `party`, `alreadyVoted`, `voteEpoch`, `dateVotedStr`, `timeVotedStr`.
- Constructor: `User(string name = "")`.
- `bool castVote(char choice)` maps A/a to `"Elves"` and B/b to `"Dwarves"`. 🔧 It should return `false` on any other input, and set `alreadyVoted`, the epoch, the date, and the time on success.
- `bool recordVote(string filename)` appends this user's record to the file. It returns `false` if the write fails.
- **Invariant:** if `alreadyVoted` is true, the name is valid, the party is `"Elves"` or `"Dwarves"`, and the epoch, date, and time are set. `castVote` protects it. The course requires a class with private data, a constructor, and methods that enforce an invariant. [CIS](CIS_251_AI_Studio_Capstone_Guide.pdf)

**Functions**

| Function | Signature | Required behavior |
|---|---|---|
| `displayWelcome` | `void ()` | Start banner |
| `isValidName` | `bool (string name)` | Applies R2. ⚠️ A `bool` cannot report which rule failed. A string error message, as in v1, can  [11](11__Blueprint_v1.md) |
| `hasVoted` | `bool (const vector<User>&, string name)` | Case-insensitive search. Returns `true` if the name is found |
| `displayMenu` | `void ()` | Shows both candidates. Voters never see counts (R4) |
| `getTotalVotes` | `int (string filename)` | Returns the number of saved vote lines. Missing file returns `0`. 🔧 Malformed or unreadable file returns `-1`, and `main` checks for `-1` before comparing to `VOTER_BASE_TTL` |
| `declareWinner` | `bool ()` | Counts each party, applies R6, and 🔧 writes the results file |
| `displayClose` | `void ()` | End banner |
| 🔧 `loadVoters` | `bool (vector<User>&)` | Fills `users` from the file. A reference parameter fits because the function changes the caller's vector  [CIS](CIS_251_AI_Studio_Capstone_Guide.pdf) |
| 🔧 `getValidName`, `getCandidateChoice` | `bool` | Retry loops using `MAX_TRIES`. Return `false` on lockout |

⚠️ **Naming.** You flagged `users` as imprecise. I'd rename it `voters`. It still holds `User` objects, and the name says who they are.

## 🔄 4. Program Flow and Errors

**Intended flow.** Items in bold are not yet in the skeleton.

1. `displayWelcome()`.
2. **Retry loop for the name.** Use `getline`, because `cin >> fullName` reads only one word. Warn on the last try. After `MAX_TRIES` failures, show a lockout message and end with no file changes.
3. Thank the user and say you are checking their status.
4. **`loadVoters`.** If it fails, show an error and end.
5. **Create `User currentUser(fullName)` after validation.** Currently it is created empty, before the name is read.
6. If `hasVoted`, say "Sorry, our records show you've already voted." and end.
7. `displayMenu()`, then a **retry loop for the choice**. Read it as a string and require length 1, so "AB" is rejected. This also avoids the `cin` fail state.
8. `castVote`, then `recordVote`. If either returns `false`, show an error and end.
9. If `getTotalVotes(votesRecordFilename) == VOTER_BASE_TTL`, call `declareWinner()`.
10. `displayClose()`.

| Error case | Required behavior |
|---|---|
| Invalid name or choice | Specific message, counts as one attempt |
| `cin` in a fail state (if you read an `int` or `char`) | `cin.clear()` then `cin.ignore(...)`, or read a string instead |
| Missing data file | Empty list, first vote proceeds |
| Malformed file | Whole file rejected, no vote |
| Unwritable file | Error message, vote not counted |
| Results file already exists | Do not overwrite |

The course requires that invalid input, range errors, missing files, malformed records, and failed saves never cause unexplained crashes or silent data loss. The concepts map to weeks as follows: decisions and loops to Weeks 3–4, functions, strings, and references to Weeks 5–7, classes to Week 8, and files, vectors, and algorithms to Weeks 12–13. [CIS](CIS_251_AI_Studio_Capstone_Guide.pdf)

## ✅ 5. Test Plan and Submission

The course requires at least 10 tests, each with an expected result you predict before running and an observed result you record afterward. They must cover boundaries, invalid input, a missing file, a malformed file, and a failed save. Rows assume the two-word name rule. Change T01–T03 if you pick three words. [CIS](CIS_251_AI_Studio_Capstone_Guide.pdf)

| ID | Rule | Input / state | Expected (predict first) |
|---|---|---|---|
| T01 | R2 | "Abe Vagoda" | Accepted |
| T02 | R2 | "Abe" | Rejected, one word |
| T03 | R2 | "Abe Manley Vagoda" | Rejected |
| T04 | R2 | Name of exactly 250 characters, then 251 | Accepted, then rejected |
| T05 | R2 | Name containing `\|` | Rejected |
| T06 | R3 | Choice "a", "B", "C", "", "AB" | Two accepted, three rejected |
| T07 | R1 | Same name in a different case, second run | Duplicate rejected |
| T08 | R7 | 4 invalid names in a row | Lockout, file unchanged |
| T09 | R7 | Valid name on the 4th try | Accepted |
| T10 | R7 | 4 invalid choices in a row | Lockout, no vote saved |
| T11 | Files | Missing `votes_recorded.txt` | `getTotalVotes` returns 0, first vote saved |
| T12 | Files | File with 3 valid lines | `getTotalVotes` returns 3 |
| T13 | Files | Line with the wrong field count | Whole file rejected, `getTotalVotes` returns -1 |
| T14 | R5 | Unwritable file | Error message, vote not counted |
| T15 | R6 | Count reaches 4, with a 2–2 tie | Winner per your chosen tie rule |
| T16 | Persistence | Vote, close, rerun, reload | Same voter rejected |

You also need one real AI-generated logic error that you correct, retest, and cover with a regression test. Do not invent one. If testing finds none, consult your instructor. [CIS](CIS_251_AI_Studio_Capstone_Guide.pdf)

**Submission checklist** [CIS](CIS_251_AI_Studio_Capstone_Guide.pdf)
- Source, sample data with fictional names, and a README.
- The README should include rule IDs, the data dictionary, the invariant, function signatures, file and error policies, the build and run commands, a requirements-to-tests mapping, and the line "No runtime API calls; no key required".
- A dated, one-page Blueprint.
- At least 3 design records and 5 significant AI exchanges, with one accepted and one rejected suggestion and the reasons.
- A reflection of about one page in your own words.

**Milestone status.** Your header lists the milestone as requirements, pseudocode, class/function plan, file-persistence plan, and test plan, built with only concepts you have been taught . This document covers the requirements, the class/function plan, the file plan, and the test plan. Your pseudocode covers the rest.

Before your next coding session, settle the two ⚠️ rules, R2 and R6. The tests, the validator, and `declareWinner` all depend on them.