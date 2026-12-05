# 🗳️ Algorithmic Blueprint (Draft v1)

I built this from the source-of-truth design doc and the capstone guide's blueprint checklist. That checklist asks for I/O, storage, rules, a loop, and class and function roles on one page. Where your pseudocode left a gap, I marked the assumption with ⚠️. The questions at the end could change those assumptions.

## 🧱 Constants and Storage

- `const int REGISTERED_VOTERS_TTL` ⚠️ (value TBD).
- `const int MAX_NAME_LEN = 250`.
- File-name constants: `already_voted.txt`, `votes_for_elves.txt`, `votes_for_dwarves.txt`, `election_results.txt`.
- `vector<User> alreadyVoted` (starts empty and is loaded from file).
- Party and candidate constants: Elf (Elvis Everton), Dwarf (Denny Dwarfman).
- Cheat-code name: `"Rumplestiltskin"`.

## 🏛️ Class and Function Roles

| Unit                                         | Role                                                                                                                                                                                                                                   |
| -------------------------------------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| `class User`                                 | Private `fullName`. The constructor rejects an invalid name. The invariant is that the name is non-empty, at most 250 characters, and has at least two words. It has a `getFullName()` getter and a case-insensitive `matches(other)`. |
| `loadVoters(vector<User>& out)`              | Reads `already_voted.txt` into the vector. It is the reference-parameter function, since it fills the caller's vector and avoids a copy. It returns false on a missing or malformed file.                                              |
| `isValidName(string)`                        | Guard clauses for length, empty input, and word count.                                                                                                                                                                                 |
| `hasVoted(const vector<User>&, const User&)` | Case-insensitive search, using `find_if`.                                                                                                                                                                                              |
| `recordVote(user, party)`                    | Appends to the party file and to `already_voted.txt`. It returns true only if both writes succeed.                                                                                                                                     |
| `getVotesForParty(party)`                    | Counts the lines in the party file, case-insensitively.                                                                                                                                                                                |
| `declareWinner()`                            | Computes totals and percentages, applies the cheat code, and writes `election_results.txt`.                                                                                                                                            |
| `reportResults()`                            | Reads the results file back and displays it.                                                                                                                                                                                           |

## 🔄 Main Flow

1. Display the welcome banner.
2. **Loop:** prompt for the full name until `isValidName` passes. Offer a quit option or a retry limit ⚠️.
3. Build the `User` and call `loadVoters`. If the file is missing, treat it as an empty list for the first run. If it is malformed, show an error and exit.
4. If `hasVoted` is true, display "Sorry, but our records show you have already voted" and exit.
5. **Loop:** display the ballot (A = Elf, B = Dwarf) and read a choice until it is `A` or `B`, in either case.
6. Call `recordVote`. If it fails, show an error and exit without counting the vote. If it succeeds, thank the voter.
7. Count the lines in `already_voted.txt`. If the count equals `REGISTERED_VOTERS_TTL`, call `declareWinner()` and then `reportResults()`.
8. Display the end-of-program message and exit.

## 🏆 declareWinner() Logic

1. Get `elfVotes` and `dwarfVotes` with `getVotesForParty`.
2. The winner is the party with more votes. Tie behavior is TBD ⚠️.
3. **Cheat code:** if the final voter's name equals "Rumplestiltskin" (case-insensitive) and the Elves won, the Dwarves win instead. Append the notice only in that case.
4. Compute each percentage as `votes / total * 100`, to 2 decimals.
5. Write the results file in the layout from your design doc.
6. Guard: if the results file already exists, refuse to overwrite it.

## 📏 Business Rules

1. One vote per person, with a case-insensitive name match.
2. Counts and totals are never shown to regular voters.
3. A vote counts only if both file writes succeed.
4. The results file is written once, and the program won't reopen it for writing.

## ✅ Success Criteria

- Every invalid name or choice is rejected with a message and no crash.
- A duplicate voter is rejected 100% of the time.
- The Elf and Dwarf counts sum to the total number of voters.
- The two percentages sum to 100.00 (±0.01).
- The program handles a missing file, a malformed file, and a failed write without crashing.

## ❓ Questions

1. **Tie risk:** With two candidates, an even voter total allows a tie, and an odd total can never tie. Do you want an odd total, or an even one with a tie-break rule? I recommend odd. It removes the tie problem, and the percentages don't need to divide evenly.
2. **`REGISTERED_VOTERS_TTL`:** What value should it have for the demo? A small number like 3 or 5 keeps the 2-minute recording manageable.
3. **Cheat code and the final voter:** Should the cheat-code check run on the last voter's name only? Your notes say yes, so I assumed so.
4. **Class vs. struct:** The capstone guide requires a class with private data, a constructor, and an invariant. Your notes say "struct class." Is it okay to make `User` a true class, as in my draft?
5. **Name validation:** Should I require at least two words ("First Last") and reject digits and symbols? Should hyphens and apostrophes be allowed (e.g., "O'Brien", "Mary-Anne")?
6. **Retry limits:** Should invalid input re-prompt forever, or give up after a set number of tries?
7. **Fraud log:** Is it in or out of the blueprint? The capstone only requires the base features, so I'd leave it off the one-page version.
8. **Handwritten page:** The guide wants the blueprint handwritten on one page, saved as `Blueprint_v1.pdf`. Do you want me to trim this draft to fit one page?
