# 🧱 Class and Function Plan


- **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
- **Assignment:** Week 15 — Capstone Preparation: Architecture, Integration, Documentation, and Demonstration
- **Author:** Eric L. Hepperle
- **Program:** Simple Election Simulator
- **Updated:** 2026-11-30, 7:37 PM CST


***

## 📌 Document Purpose

This document lists every constant, class member, and function in the program, with its signature, purpose, and status. It also explains why each reference parameter exists and records the design decisions made so far. Use it to explain any class or function aloud.


> Status key: ✅ in the skeleton, 🔧 planned for a later increment.

## 🏷️ 1. Constants and Globals

| Name | Value | Status |
|---|---|---|
| `VOTER_BASE_TTL` | 4 (hidden from voters) | ✅ |
| `MAX_TRIES` | 4, shared by both retry loops | ✅ declared, loops 🔧 |
| `MAX_NAME_LEN` | 250 (full name) | ✅ declared, check 🔧 |
| `votesRecordFilename` | `"votes_recorded.txt"` | ✅ |

## 🧍 2. Class `User`

| Member | Type | Initial value | Saved? |
|---|---|---|---|
| `fullName` | `string` | `""` | Yes |
| `party` | `string` | `""` | Yes |
| `alreadyVoted` | `bool` | `false` | No (a line in the file means yes) |
| `voteEpoch` | `long` | `0` | Yes |
| `dateVotedStr` | `string` | `""` | Yes |
| `timeVotedStr` | `string` | `""` | Yes |

| Method | Behavior | Status |
|---|---|---|
| `User(string name = "")` | Stores the name | ✅ |
| `getFullName() const`, `getParty() const`, `getEpoch() const` | Read-only getters | ✅ |
| `bool castVote(char choice)` | Sets `party` and returns `true` in the A/a branch and the B/b branch. Returns `false` at the end for anything else | ✅ |
| `bool recordVote(string filename)` | Appends one line. `false` if the write fails | stub ✅ / writing 🔧 |
| 🔧 `castVote` stamping | Also sets `alreadyVoted`, `voteEpoch`, `dateVotedStr`, `timeVotedStr` | 🔧 |

**Invariant:** if `alreadyVoted` is true, the name is valid, the party is `"Elves"` or `"Dwarves"`, and the epoch, date, and time are set. `castVote` protects it.

## ⚙️ 3. Functions

| Function | Signature | Behavior | Status |
|---|---|---|---|
| `displayWelcome` | `void ()` | Start banner | ✅ |
| `readLine` | `bool (const string& prompt, string& text)` | Prompt, then `getline`. `false` if input ended | ✅ |
| `isValidName` | `bool (const string& name)` | Checks one name part (R2) | stub ✅ / rules 🔧 |
| `loadUsers` | `bool (const string& filename, vector<User>& users)` | Fills `users` from the file | stub ✅ / code 🔧 |
| `hasVoted` | `bool (const vector<User>&, string name)` | Case-insensitive search with `find_if` | stub ✅ / code 🔧 |
| `displayMenu` | `void ()` | Shows A) Elves, B) Dwarves | ✅ |
| `getTotalVotes` | `int (string filename)` | 0 missing or empty, N valid lines, -1 malformed or unreadable | stub ✅ / code 🔧 |
| `declareWinner` | `bool ()` | Applies R6, writes results | stub ✅ / code 🔧 |
| `displayClose` | `void ()` | End banner | ✅ |
| `sortUsersByEpoch` | `void (vector<User>&)` | Orders users by epoch, so the second-to-last voter can be found | 🔧 added later |
| `splitString`, `joinStrings` | helpers | See `04_File_Persistence_Plan.md` | 🔧 |

## 🔗 4. Reference Parameters

- `const string&` in `readLine`'s prompt, `isValidName`, and `loadUsers`'s filename: read-only, no copy.
- `string&` in `readLine`: the function fills the caller's string.
- `vector<User>&` in `loadUsers`: the function must fill the caller's vector.
- `const vector<User>&` in `hasVoted`: read-only, no copy.

## ⚖️ 5. Decision: `isValidName` Return Type

| | A: `bool` | B: error `string` (empty = valid) |
|---|---|---|
| Pros | Reads naturally: `if (!isValidName(x))`. Matches the skeleton. Simple to test. | Can say exactly which rule failed. One function holds all messages. |
| Cons | Cannot say which rule failed. The caller prints a general message. | Easy to misread: an empty string means success. `if (isValidName(x))` would be a bug. Harder for beginners. |

**Chosen: A (`bool`).** It matches the skeleton. The caller prints one message that lists all name rules. Option B is a later upgrade if you want specific messages.

## 📥 6. Decision: When to Load `users`

| | A: at the top, `vector<User> users = mapUsersFromFile(filename)` | B: after the name is valid |
|---|---|---|
| Pros | One line. The vector is ready everywhere. | Nothing touches the file if the name is bad. Fits the "checking your status" message. A failed load can return `false`. |
| Cons | Reads the file before any input. A function that returns the vector cannot report a malformed file, except by returning an empty vector, which looks like a first run. | One extra statement in `main`. |

**Chosen: B**, with `bool loadUsers(const string&, vector<User>&)`. A plain `while (getline(...))` loop fills the vector. A "map" step with `std::transform` would add complexity: it works on whole ranges, so reporting one bad line is awkward. A loop is clearer.

## 🧪 7. Sentinel Values

| Where | Sentinel | Meaning |
|---|---|---|
| `getTotalVotes` | `0` | File missing or empty |
| `getTotalVotes` | `-1` | File malformed or unreadable |
| `voteEpoch` | `0` | No vote time yet |
| `party`, `dateVotedStr`, `timeVotedStr` | `""` | Not set |
| `alreadyVoted` | `false` | No vote cast yet |
| `voteChoice` in `main` | `'\0'` | No choice read yet |
| `castVote`, `recordVote`, `loadUsers` | `false` | Failed |

These are the minimum set. A search function that returns a position would also need `-1` for "not found", but none is planned.

## 🔨 8. Incremental Build Order

| Step | Add | Test IDs |
|---|---|---|
| 1 | Skeleton compiles (done) | smoke run |
| 2 | `isValidName` rules and the `MAX_NAME_LEN` check | T01–T05 |
| 3 | Choice check and `castVote` stamping | T06 |
| 4 | `splitString`, `joinStrings`, `toRecord`, `recordVote` | T14 |
| 5 | `loadUsers`, `hasVoted` | T07, T11, T13, T16 |
| 6 | `getTotalVotes` | T11, T12, T13 |
| 7 | `sortUsersByEpoch`, `declareWinner`, results file | T15, T17–T19 |
| 8 | Retry loops with `MAX_TRIES` | T08–T10 |
