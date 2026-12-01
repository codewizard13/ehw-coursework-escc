# 🧱 Class and Function Plan


- **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
- **Assignment:** Week 15 — Capstone Preparation: Architecture, Integration, Documentation, and Demonstration
- **Author:** Eric L. Hepperle
- **Program:** Simple Election Simulator
- **Updated:** 2026-11-29, 6:25 PM CST


***


> Column "Status" compares the plan to the compile skeleton: ✅ in skeleton, 🔧 to add, 🐞 in skeleton but needs a fix.

## 🏷️ 1. Constants and Globals

| Name | Value | Status |
|---|---|---|
| `VOTER_BASE_TTL` | 4 (hidden from voters) | ✅ |
| `votesRecordFilename` | `"votes_recorded.txt"` (make `const`) | ✅ |
| `MAX_TRIES` | 4, shared by both retry loops | 🔧 |
| `MAX_NAME_LEN` | 250 | 🔧 |

## 🧍 2. Class `User`

| Member | Type | Purpose | Saved? |
|---|---|---|---|
| `fullName` | `string` | Voter name | Yes |
| `party` | `string` | `"Elves"` or `"Dwarves"` | Yes |
| `alreadyVoted` | `bool` | Starts `false`, set by `castVote` | No (a line in the file means yes) |
| `voteEpoch` | `long` (🔧 consider `time_t`) | Authoritative vote time | Yes |
| `dateVotedStr` | `string` | Display date | Yes |
| `timeVotedStr` | `string` | Display time | Yes |

**Constructor:** `User(string name = "")`.

**Methods**

| Method | Result | Status |
|---|---|---|
| `bool castVote(char choice)` | Sets party. 🐞 Must return `false` on other input, and set flag, epoch, date, time on success | 🐞 |
| `bool recordVote(string filename)` | Appends one record. `false` if the write fails | stub |
| 🔧 `getFullName()`, `getParty()`, `getEpoch()` | Read-only getters (`const`) | 🔧 |
| 🔧 `toRecord()` | Returns the file line for this voter | 🔧 |

**Invariant:** if `alreadyVoted` is true, the name is valid, the party is `"Elves"` or `"Dwarves"`, and the epoch, date, and time are set. `castVote` protects it.

## ⚙️ 3. Functions

| Function | Signature | Behavior | Status |
|---|---|---|---|
| `displayWelcome` | `void ()` | Start banner | ✅ |
| `isValidName` | `bool (string name)` | Applies R2 | stub |
| `hasVoted` | `bool (const vector<User>&, string)` | Case-insensitive search | stub |
| `displayMenu` | `void ()` | Shows both parties | ✅ placeholder |
| `getTotalVotes` | `int (string filename)` | 0 = missing file, N = valid lines, -1 = malformed or unreadable | stub (returns 0) |
| `declareWinner` | `bool ()` | Counts, applies R6, writes results | stub |
| `displayClose` | `void ()` | End banner | ✅ |
| `loadVoters` | `bool (vector<User>&)` | Fills the caller's vector | 🔧 |
| `getValidName` | `bool (string&)` | Retry loop with `MAX_TRIES` | 🔧 |
| `getCandidateChoice` | `bool (char&)` | Retry loop with `MAX_TRIES` | 🔧 |

## 🔗 4. Reference Parameters (justification)

- `const vector<User>&` in `hasVoted`: read-only, avoids copying the list.
- `vector<User>&` in `loadVoters`: the function must fill the caller's vector.
- `string&` / `char&` in the retry functions: they return a value and a success flag together.

## 🧭 5. Design Choices to Record

| Decision | Option A | Option B | Current lean |
|---|---|---|---|
| `isValidName` return | `bool` (skeleton) | error `string` (can say which rule failed) | ⚠️ undecided |
| Collection name | `users` (skeleton) | `voters` (more precise) | `voters` |
| Choice input | `char` with `cin >>` (accepts "AB" as A) | `string`, require length 1 | `string` |
| Name input | `cin >>` (one word only) | `getline` | `getline` |

## 🐞 6. Known Skeleton Issues to Fix

- `cin >> fullName` reads one word. Use `getline`.
- `currentUser` is created before the name is read. Create it after validation.
- `castVote` returns `true` on invalid input.
- `users` is never loaded, so `hasVoted` always searches an empty list.
- `main` compares `getTotalVotes` to 4 without handling `-1`.
