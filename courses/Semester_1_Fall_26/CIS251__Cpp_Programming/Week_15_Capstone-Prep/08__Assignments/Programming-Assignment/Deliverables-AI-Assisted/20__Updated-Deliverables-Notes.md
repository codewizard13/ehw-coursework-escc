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