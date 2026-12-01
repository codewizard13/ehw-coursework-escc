# 💾 File Persistence Plan


- **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
- **Assignment:** Week 15 — Capstone Preparation: Architecture, Integration, Documentation, and Demonstration
- **Author:** Eric L. Hepperle
- **Program:** Simple Election Simulator
- **Updated:** 2026-11-30, 7:37 PM CST


***

## 📌 Document Purpose

This document describes how votes are saved to and loaded from disk: file names, the record layout, how lines are split and joined, and what happens when a file is missing, damaged, or unwritable. It supports requirements R1, R5, and R6.


## 📁 1. Files

| File | Purpose | Created by |
|---|---|---|
| `votes_recorded.txt` | One line per saved vote. Source of truth for duplicates and counts. | `recordVote` (append) |
| `election_results.txt` | Final counts and winner. | `declareWinner` |

## 🧾 2. Record Format

One record per line. Fields are joined by a single `|` with no spaces.

```text
2026-11-30|19:37:00|1796000220|Abe Vagoda|Elves
```

| # | Field | Maps to | Notes |
|---|---|---|---|
| 1 | Date | `dateVotedStr` | Display copy |
| 2 | Time | `timeVotedStr` | Display copy |
| 3 | Epoch | `voteEpoch` | Digits only. Authoritative time |
| 4 | Full name | `fullName` | `firstName + " " + lastName`. No `\|` |
| 5 | Party | `party` | `Elves` or `Dwarves` |

The epoch in the example is illustrative. A single `|` is used because `getline` accepts only a one-character delimiter .

## 🔒 3. Delimiter Policy

Names may not contain `|`. `isValidName` rejects it before the name is saved, so a record always has exactly 5 fields.

## ✂️ 4. Splitting and Joining with `<sstream>`

`istringstream` lets `getline` read a string as if it were a file, with a delimiter :

```cpp
vector<string> splitString(const string &text, char delimiter)
{
  vector<string> parts;
  istringstream stream(text);
  string part;
  while (getline(stream, part, delimiter))
  {
    parts.push_back(part);
  }
  return parts;
}

string joinStrings(const vector<string> &parts, const string &delimiter)
{
  string result;
  for (size_t i = 0; i < parts.size(); i++)
  {
    if (i > 0) result += delimiter;
    result += parts[i];
  }
  return result;
}
```

| Approach | Added code | Notes |
|---|---|---|
| Inline `getline` five times on one `istringstream` | None, no helper functions | Simplest. Repeats the same pattern for load only |
| `splitString` and `joinStrings` helpers | About 20 lines, plus `<sstream>` | Reusable. `toRecord` joins and `loadUsers` splits, so save and load mirror each other. Recommended |
| Manual `find` and `substr` loop | Longest and easiest to get wrong | No `<sstream>` needed |

**Chosen: helper functions.** The extra cost is two short functions. The benefit is one place to change the delimiter. After splitting, `loadUsers` checks that there are exactly 5 parts, because a trailing empty field is not produced by `getline`.

## 📖 5. Load Policy (`loadUsers`)

1. Open `votes_recorded.txt`.
2. If it does not exist, return `true` with an empty `users` list. This is the first run.
3. For each line, split on `|` and check: 5 parts, epoch all digits, party is `Elves` or `Dwarves`.
4. If any line fails, clear `users`, return `false`, and accept no vote.
5. Otherwise add one `User` per line.

## ✍️ 6. Save Policy (`recordVote`)

- Open in append mode so earlier votes are never overwritten.
- If the open or the write fails, return `false`. `main` shows an error and the vote does not count (R5).
- Write exactly one line per vote.

## 🔢 7. Count Policy (`getTotalVotes`)

| Condition | Return |
|---|---|
| File missing or empty | 0 |
| File has N valid lines | N |
| File unreadable or malformed | -1 |

`main` checks for `-1` before comparing to `VOTER_BASE_TTL`.

## 🏆 8. Results and Ordering (R6)

1. Count lines per party.
2. If counts differ, the larger party wins.
3. On a tie, sort `users` by epoch with `sortUsersByEpoch`, then take the party of the second-to-last voter. Use `stable_sort` so two votes with the same epoch keep their file order.
4. Write `election_results.txt`. If it already exists, do not overwrite it.

## 🧯 9. Failure Summary

| Failure | Result | State change |
|---|---|---|
| Missing votes file | Empty list | None |
| Malformed line | Error, no vote | None |
| Write fails | Error, vote not counted | None |
| Results file exists | Message, not overwritten | None |

## 🔄 10. Persistence Check

Vote, close the program, rerun, and enter the same name. The program must reject the duplicate. This proves both the save and the reload.
