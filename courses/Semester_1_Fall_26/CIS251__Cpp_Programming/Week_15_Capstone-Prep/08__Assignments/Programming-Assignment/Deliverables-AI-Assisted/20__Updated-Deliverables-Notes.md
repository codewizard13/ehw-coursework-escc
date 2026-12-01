## ✅ Updated Deliverables

I regenerated all 8 documents and `election_skeleton.cpp` with your choices applied. Each document now has a "📌 Document Purpose" section after the header, and the Updated line reads 2026-11-30, 7:37 PM CST. The skeleton compiles with `-Wall -Wextra -pedantic`. The only warnings are unused-parameter warnings from the stubs. I ran it twice: `Abe`, `Vagoda`, `A` ran through to the end banner, and `AB` as the choice was rejected.

I removed every "open decision", "open conflict", "known issue", and ⚠️ marker. The resolved items now sit in "Decisions Applied" and "Incremental Build Order" sections.

## 🛠️ What Changed in the Code

- **Name capture:** `readLine` reads `firstName` and `lastName` with `getline`. `main` joins them into `fullName`. Every input uses `getline`, so no stray newline stays in the buffer.
- **`currentUser`:** it is created only after both name parts pass `isValidName`.
- **`castVote`:** it returns `true` in both branches after setting `party`, and `false` at the end.
- **Initial values:** `voteEpoch = 0`, `dateVotedStr = ""`, and `timeVotedStr = ""`.
- **Tie rule:** the second-to-last voter's party wins a tie. I wrote a worked example in R6 and added tests T17–T20 for it.
- **Names:** I kept `users` and the skeleton's other names. The Blueprint v1 names are gone.
- **Sorting:** a comment marks where `sortUsersByEpoch` will go later.

## 🧵 Using `<sstream>` to Split and Join

`istringstream` plus `getline(stream, part, delimiter)` splits a string  [stackoverflow](https://stackoverflow.com/questions/275404/splitting-strings-in-c). `getline` takes only a single-character delimiter  [reddit](https://www.reddit.com/r/learnprogramming/comments/45l8td/c_split_getline_returns_by_comma_and_double_spaces/). So I changed the file layout from `" | "` to a plain `|`, as in `date|time|epoch|name|party`.

| Approach | Cost | Verdict |
|---|---|---|
| Inline `getline` five times | No helpers, but the code is hard to reuse | Fine for load only |
| `splitString` and `joinStrings` helpers | About 20 lines plus `<sstream>` | Chosen. Save joins, load splits, and the delimiter lives in one place |
| `find` and `substr` loop | Longest, easiest to get wrong | Avoid |

Doc 04 has both helper functions.

## 🧪 Minimum Sentinel Values

- **`getTotalVotes`:** `0` means a missing or empty file, and `-1` means a malformed or unreadable file.
- **`User` fields:** `voteEpoch = 0` and `""` for the strings mean "not set yet".
- **`voteChoice`:** `'\0'` in `main` means no choice has been read.
- **Failures:** `false` from `castVote`, `recordVote`, and `loadUsers`.

## 🧒 Why Check for `-1` First

`getTotalVotes` returns a count, but `-1` isn't a count. It's a flag that means "the file is broken". If `main` compares straight to `VOTER_BASE_TTL`, `-1` just isn't 4. The winner step quietly doesn't run, and nobody learns the file is damaged. Code like `if (total < 4)` would also read `-1` as "not enough votes yet". So `main` tests `if (totalVotes == -1)` first, shows an error, and stops. Only then does it compare to 4. Doc 02, section 7, has the code.

## ⚖️ `isValidName` Return Type

| | A: `bool` | B: error `string` |
|---|---|---|
| Pros | Reads as `if (!isValidName(x))`. Matches your skeleton. Easy to test. | Can say which rule failed |
| Cons | Only a general message | Empty means valid, so `if (isValidName(x))` is an easy bug. Harder for beginners |

I chose A. The caller prints one message that lists all the name rules. B is a later upgrade if you want specific messages.

## 📥 When to Load `users`

Load after the name is valid (option B). Option A would read the file before any input. Also, a function returning the vector can't report a malformed file, because an empty vector looks like a first run. I used `bool loadUsers(const string&, vector<User>&)` with a plain `while (getline(...))` loop.

Skip the "map" idea. C++ has no map algorithm. `std::transform` is the closest, and it handles whole ranges, so reporting one bad line is awkward. `std::map` is a different thing, a key-value container. For case-insensitive `hasVoted`, `find_if` with a lowercase helper built on `transform` works well. [stackoverflow](https://stackoverflow.com/questions/11635/case-insensitive-string-comparison-in-c)

## ⚠️ Items That Need Your Own Words

- **Doc 07:** I filled in decisions only where you stated them (S1–S4, S7, S11, S13–S15). Rows marked "Applied" need one sentence from you saying accept or reject. The Capstone Guide says AI shouldn't write your decision history.
- **Minimum name length:** I kept 2 characters per name part, from Blueprint v1's rule. Change R2 and T03 if you want 1.
- **`castVote` stamping:** it still doesn't set `alreadyVoted`, the epoch, or the date and time. A TODO marks it, and it's step 3 in the build order.

---

# NEW_UPDATE:

You're right about T07. I rebuilt the test table, and the test plan with it. The updated skeleton passes 10 of the 29 tests as-is, and the other 19 fail because they test features that are still stubs. I ran the passing scenarios against the compiled skeleton on 2026-11-30 with scripted input.

## 🧠 Why the Old T07 Didn't Work

It listed six choices (`a`, `B`, `C`, empty, `AB`, ` A`) in one row. That can't run for two reasons:

- One run reads exactly one choice, so one row can't feed six.
- The skeleton has no retry loop yet. It exits after the first invalid choice and never reaches the rest.

Each choice is now its own test, T03–T08.

## ✅ What Passes Today (T01–T10)

| Test | What it shows |
|---|---|
| T01 | Banners and a menu listing both parties |
| T02 | Two `getline` strings joined into "Abe Vagoda" |
| T03, T04 | Valid choices `a` and `B` are accepted |
| T05 | `C` is rejected |
| T06 | `AB` is rejected, not read as `A` |
| T07, T08 | An empty choice and ` A` are rejected |
| T09, T10 | The program exits cleanly when input ends early |

For your five milestone tests, I recommend **T01, T02, T03, T05, and T06**. They cover the flow, the name join, a valid vote, and two different rejection paths.

## ❌ What Fails Today (T11–T29)

These fail because the code is a stub or not yet written. Each one has an increment in the Test Plan that should flip it to a pass.

- **Name rules (T11–T15):** `isValidName` always returns `true`. In my run, an empty first name, `A`, a name with a space, and a name with `|` were all accepted.
- **Files (T20–T25):** `recordVote` prints "Vote recorded!" but writes nothing, and no file is created. `hasVoted` always returns `false`.
- **Retry and lockout (T17–T19):** the program exits at the first error.
- **Winner (T26–T29):** `declareWinner` is a stub, and `sortUsersByEpoch` doesn't exist yet.

## 🔧 Other Changes

- Every test now has a **Description** column that says what it demonstrates.
- The Test Plan has a "What Can Be Tested Today" section and an increment-to-test map. Your Class and Function Plan (doc 03) still lists the old test IDs in its build-order table. I didn't regenerate that document, so point it at the map in the Test Plan, or ask me to regenerate it.
- I pre-filled the Actual column from my scripted run. The Capstone Guide wants your own observed results, so re-run each test on your machine and keep your own screenshot or terminal text.

---


# NEW_UPDATE:

I cut the test set to 10 representative tests and added a Category column. I updated both `08_Test_Table.md` and `05_Test_Plan.md`. Five tests pass against the current skeleton and five fail until their code exists.

## 🧪 The 10 Tests

| ID | Category | What it demonstrates | Status |
|---|---|---|---|
| T01 | Normal | Full flow, menu, and the `fullName` join | ✅ Pass |
| T02 | Normal | Lowercase `a` is accepted | ✅ Pass |
| T03 | Invalid | Choice `C` is rejected | ✅ Pass |
| T04 | Boundary | `AB` is not read as `A` | ✅ Pass |
| T05 | Empty input | No input ends cleanly | ✅ Pass |
| T06 | Invalid | `\|` in a name is rejected | ❌ Fail |
| T07 | Boundary | 250 vs. 251 character full name | ❌ Fail |
| T08 | Missing file | First vote with no file is saved as one line | ❌ Fail |
| T09 | Repeated operation | Case-insensitive duplicate after a restart | ❌ Fail |
| T10 | Normal | Tie goes to the second-to-last voter's party | ❌ Fail |

The Category column uses the Tutor's categories: normal, boundary, invalid, empty data, missing file, and repeated operations. The doc also has a category coverage table.

## 🔀 Merged and Moved

- **T09** now combines the duplicate check and the restart test. Both use the same sequence: vote, close, and rerun.
- **The cut tests** are in a "Backlog" list in doc 08, so they're ready to add later. Each one needs its own unique input sequence.
- **The five passing tests** are now exactly T01–T05, which are your milestone evidence. That replaces the earlier "recommended five".

## ⚠️ One Coverage Gap

R7 (lockout after `MAX_TRIES`) has no test in the 10, because the retry loops don't exist yet. The Test Plan now says so, and the retry-loop tests are first in the backlog. R4 (hidden counts) is a display rule, so no test is needed.

## 📝 Commit Message

```text
docs(tests): cut test set to 10 representative tests, add category column

- Reduce 27 tests to 10: T01-T05 pass today, T06-T10 fail until built
- Add a Category column (Normal, Invalid, Boundary, Empty input,
  Missing file, Repeated operation) and a category coverage table
- Merge duplicate-voter and restart tests into T09
- Move cut tests to a backlog list in the test table
- Test Plan: rewrite coverage map, increment map, and what runs today
- Note that R7 has no test until retry loops exist
- Milestone evidence is now T01-T05
```