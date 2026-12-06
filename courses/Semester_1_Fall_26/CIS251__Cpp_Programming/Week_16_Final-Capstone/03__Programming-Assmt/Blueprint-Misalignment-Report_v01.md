# Blueprint Misalignment Report

## Source of Truth

The active source of truth is
`03__Programming-Assmt/100__Election-Sim.cpp`.

The original
`00__wk-15-ref/election_skeleton.cpp`
is preserved only as historical Week 15 material and was not modified.

The active source has the same relevant API and control flow as the historical
compile skeleton, with the filename and location changed.

## Confirmed Alignments

The updated blueprints now match the following source details:

1. First and last names are read and validated separately.
2. `isValidName()` validates one name part.
3. `VOTER_BASE_TOTAL` is the active threshold constant.
4. `MAX_TRIES` is documented only as an available constant, not as active
   retry behavior.
5. `votes_recorded.txt` is the only vote-record file.
6. Each vote record is pipe-delimited:
   `date|time|epoch|name|party`.
7. `loadUsers`, `hasVoted`, `castVote`, `recordVote`, `getTotalVotes`, and
   `declareWinner` are the active function/class units.
8. Missing vote data is treated as an empty first run.
9. Malformed or unreadable vote data produces an error.
10. A or a selects Elves; B or b selects Dwarves.
11. The ballot choice is read once in the current skeleton.
12. The final 14-step main flow matches the active `main()` sequence.

## Removed Blueprint Assumptions

The active blueprint set no longer describes these source-absent features:

- Separate `already_voted.txt`, Elf, Dwarf, or election-results files.
- `loadVoters`, `getVotesForParty`, or `reportResults` when they are not
  implemented in the active source.
- A constructor that rejects invalid names.
- Automatic name or ballot-choice retry loops.
- Percentages or an election-results file.
- The `"Rumplestiltskin"` cheat code.
- A more-votes-wins-only tie rule.

## Winner Rule

The source currently states that a tie goes to the party opposite the
second-to-last voter, using the voter epoch. The updated blueprints retain
that rule.

For a tie, the implementation must identify the second-to-last record reliably
and use epoch plus input order if epochs are equal.

## Active 14-Step Main Flow

1. Display the welcome banner.
2. Read and validate the first name.
3. Read and validate the last name.
4. Combine them into `fullName`.
5. Construct `User`.
6. Load `votes_recorded.txt` into `vector<User>`.
7. Treat a missing file as empty and stop on malformed data.
8. Reject a case-insensitive duplicate voter.
9. Display the ballot menu.
10. Read and validate one choice.
11. Call `castVote()`.
12. Call `recordVote(votesRecordFilename)`.
13. Count valid records and call `declareWinner()` when total equals
    `VOTER_BASE_TOTAL`.
14. Display the closing message.

## Final Blueprint Consolidation

The rough draft and Blueprint v1 have been merged into:

- `02__Blueprint/10__Algorithmic-Blueprint.md`

That file is now the only blueprint in `02__Blueprint/`. It is the final
blueprint source of truth. `100__Election-Sim.cpp` remains the project source
of truth.

This report and the development log were retained as project documentation.
The historical Week 15 folder was not changed.
