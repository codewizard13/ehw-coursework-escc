# 💾 File Persistence Plan


- **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
- **Assignment:** Week 15 — Capstone Preparation: Architecture, Integration, Documentation, and Demonstration
- **Author:** Eric L. Hepperle
- **Program:** Simple Election Simulator
- **Updated:** 2026-11-29, 6:25 PM CST


***


## 📁 1. Files

| File | Purpose | Created by |
|---|---|---|
| `votes_recorded.txt` | One line per saved vote. Source of truth for duplicates and counts. | `recordVote` (append) |
| `election_results.txt` 🔧 | Final counts and winner. | `declareWinner` |

The results file name is a proposal. The skeleton does not name it yet.

## 🧾 2. Record Format 🔧

One record per line. Fields are joined by `" | "`. This layout is inferred, because `recordVote` is still a TODO.

```text
2026-11-29 | 18:25:00 | 1796000700 | Abe Vagoda | Elves
```

| # | Field | Maps to | Notes |
|---|---|---|---|
| 1 | Date | `dateVotedStr` | Display copy |
| 2 | Time | `timeVotedStr` | Display copy |
| 3 | Epoch | `voteEpoch` | Digits only. Authoritative time |
| 4 | Name | `fullName` | Must not contain `\|` |
| 5 | Party | `party` | `Elves` or `Dwarves` |

The epoch value in the example is illustrative.

## 🔒 3. Delimiter Policy

Names may not contain `|`, because it would split the line into too many fields. `isValidName` rejects it before the name ever reaches the file.

## 📖 4. Load Policy (`loadVoters`)

1. Open `votes_recorded.txt`.
2. If it does not exist, return an empty list. This is the first run.
3. For each line, split into 5 fields and check: the epoch is all digits, and the party is `Elves` or `Dwarves`.
4. If any line fails, reject the whole file. Show an error and accept no vote.
5. Otherwise, build a `User` for each line and add it to the vector.

## ✍️ 5. Save Policy (`recordVote`)

- Open in append mode so earlier votes are never overwritten.
- If the open or the write fails, return `false`. The caller shows an error and the vote does not count (R5).
- Write exactly one line per vote, ending with a newline.

## 🔢 6. Count Policy (`getTotalVotes`)

| Condition | Return |
|---|---|
| File missing | 0 |
| File has N valid lines | N |
| File unreadable or malformed | -1 |

`main` must check for `-1` before comparing to `VOTER_BASE_TTL`.

## 🏆 7. Results Policy (`declareWinner`)

- Count lines per party.
- Apply the tie rule (⚠️ R6 undecided).
- Write the results file. If it already exists, do not overwrite it, and tell the user.

## 🧯 8. Failure Summary

| Failure | Result | State change |
|---|---|---|
| Missing votes file | Empty list | None |
| Malformed line | Error, no vote | None |
| Write fails | Error, vote not counted | None |
| Results file exists | Message, not overwritten | None |

## 📌 9. Not Saved

Tries counter, the ballot character, and percentages.

## 🔄 10. Persistence Check (to run later)

Vote, close the program, rerun, and enter the same name. The program must reject the duplicate. This proves the save and the reload both work.
