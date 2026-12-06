# Rough Algorithm Draft

Source of truth: `03__Programming-Assmt/100__Election-Sim.cpp`

1. Display the welcome banner.
2. Read and validate the first name.
3. Read and validate the last name.
4. Combine both parts into `fullName`.
5. Construct `User`.
6. Load `votes_recorded.txt` into `vector<User> users`.
7. If loading fails, display an error and end.
8. If `hasVoted(users, fullName)` is true, display the duplicate-voter
   message and end.
9. Display A) Elves and B) Dwarves.
10. Read one choice.
11. Call `castVote(choice)`. End with an error if it is invalid.
12. Call `recordVote(votesRecordFilename)`. End with an error if it fails.
13. Call `getTotalVotes(votesRecordFilename)`.
14. If the total is malformed, display an error and end.
15. If the total equals `VOTER_BASE_TTL`, call `declareWinner()`.
16. Display the closing message.

Name validation applies to each name part: at least 2 characters, no spaces,
no `|`, and no more than `MAX_NAME_LEN` characters.

`votes_recorded.txt` is the only data file. Its record fields are date, time,
epoch, full name, and party. A vote is recorded as one line.
