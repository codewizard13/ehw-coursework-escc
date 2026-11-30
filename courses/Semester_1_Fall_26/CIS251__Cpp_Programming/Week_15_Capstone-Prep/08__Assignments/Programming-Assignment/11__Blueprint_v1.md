# 🗺️ Algorithmic Blueprint: Simple Election Simulator (v1)

- **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
- **Assignment:** Week 15 — Capstone Preparation: Architecture, Integration, Documentation, and Demonstration
- **Author:** Eric L. Hepperle
- **Program:** Simple Election Simulator

---

### Problem statement
A small election office needs a console program that lets each registered voter vote once for one of two candidates, keeps the vote counts private until the election ends, and then reports the winner. Doing this by hand makes duplicate votes and counting errors easy to miss.

### Rules (R) with examples
- **R1**:  One vote per person. Names match case-insensitively.
    Valid: "Abe Manley Vagoda" (first time). Invalid: "abe manley vagoda" again.
- **R2**:  Name = exactly 3 words, one space between, each 2+ chars, max 250 chars,
    no "|" character.
    Valid: "Abe Manley Vagoda". Invalid: "Abe Vagoda" (needs middle name),
    "Abe M. Vagoda" (no initials), "Abe | Manley Vagoda" (pipe not allowed).
- **R3**:  Ballot choice must be A or B (either case).
    Valid: "a". Invalid: "C", "", "AB".
- **R4**:  Voters never see how many are registered or how many have voted.
- **R5**:  A vote counts only if its single line is written to already_voted.txt.
- **R6**:  Tie rule: if both parties have equal votes, the party of the LAST voter
    (largest epoch; later line wins an equal epoch) loses and the other
    party wins.
    Valid: 2-2, last voter was Dwarf -> Elves win.

### Success criteria
- 100% of invalid names/choices are rejected with a message, no crash.
- 100% of duplicate voters are rejected.
- Elf votes + Dwarf votes = number of lines in already_voted.txt.
- The two percentages add up to 100.00 (+/- 0.01).
- Missing, malformed, or unwritable files give a message, not a crash.
- In a tie, the winner is always the party opposite the last voter.

### Main algorithm

1. Display welcome banner.
2. tries = 0
   LOOP while tries < MAX_TRIES
     Ask for full name (3 words, no initials, no "|").
     If tries == MAX_TRIES - 1, warn: one more wrong attempt and you
       will be prevented from voting.
     If isValidName: leave loop. Otherwise show the specific message,
       tries++.
   If tries == MAX_TRIES: display lockout message, end program (no files changed).
3. Thank user, say we are checking the already-voted list.
4. If loadVoters fails: show error, end program.
5. If hasVoted(voters, name): "Sorry, but our records show you have
   already voted". End program.
6. Menu:
     "Please choose a candidate:"
     "A) Elvis Everton (Party: Elf)"
     "B) Denny Dwarfman (Party: Dwarf)"
   Same 4-try loop for A/B. After the last failed try, end program, no vote.
7. castVote(party), then recordVote. If false: "Your vote could not
   be recorded", end program. If true: thank the voter.
8. count = voters.size() + 1
   If count == REGISTERED_VOTERS_TTL: declareWinner(), then reportResults().
9. Display end-program message and end.

## DETAILS:

### Constants
- const int REGISTERED_VOTERS_TTL = 4    (hidden from voters; testing value)
- const int MAX_NAME_LEN = 250
- const int MAX_TRIES = 4                (first try + 3 retries)

### File names: 
- already_voted.txt
- election_results.txt

Delimiter: " | "

### Data dictionary (User record, one line per vote)

`already_voted.txt` line: Date | Time | Epoch | Full Name | Party
- dateVoted  string, e.g. "Saturday, November 28, 2026", saved (display copy)
- timeVoted  string, e.g. "7:47 PM", saved (display copy)
- voteEpoch  time_t, digits only, saved (authoritative time)
- fullName   string, valid per R2, saved
- party      string, "Elf" or "Dwarf", saved
- votedAlready  flag in the class only; a line in the file means "Yes"

Not saved: tries counter, ballot choice, percentages.
Only one data file. No separate party files or last-voter file.

### Class and function roles
class `User`
  - **private**: fullName, party, votedAlready, voteEpoch, dateVoted, timeVoted
  - **constructor**: User(name): stores name only if isValidName passes
  - **castVote(party)**: the ONLY way to set party/flag/epoch/date/time
  getFullName(), getParty(), getEpoch(), toRecord() (joins with " | ")
  - **INVARIANT**: if votedAlready == Yes, then the name is valid, party is
  Elf or Dwarf, and epoch, date and time are set. Protected by
  constructor + castVote().

- **isValidName(name)**: -> error message or ""   (guard clauses for R2)
- loadVoters(vector<User>& voters) -> bool
    reference parameter: fills the caller's vector directly, no copy.
    missing file = empty list (first run). malformed line (not 5 fields,
    or epoch not all digits) = reject whole file, show error, end
    program with no vote.
- **hasVoted(const vector<User>&, name)**: -> bool   (find_if, case-insensitive)
- **recordVote(User&)**: -> bool
    appends one line to already_voted.txt. false if the write fails.
- **getVotesForParty(const vector<User>&, party)**: -> int   (count_if)
- **getLastVoter(const vector<User>&)**: -> const User&
    largest epoch; on an equal epoch, the later line wins (use >=).
- **declareWinner()**: -> writes election_results.txt (refuses to overwrite if
    it already exists; standard C++ can't truly lock a file)
- **reportResults()**: -> reads election_results.txt and displays it



### declareWinner()
  Reload voters. elves = getVotesForParty(voters, "Elf"); dwarves = same for "Dwarf"
  If elves != dwarves: winner = party with more votes.
  If elves == dwarves (tie, R6): last = getLastVoter(voters). last.party
    loses; the other party wins.
  pct = winning votes / REGISTERED_VOTERS_TTL * 100, 2 decimals.
  election_results.txt layout:

      Winning Candidate: FirstName LastName
      Winner Party: party
      Total Voter Base: REGISTERED_VOTERS_TTL
      Votes for Elves: n
      Votes for Dwarves: n
      Percentage for Elves: xx.xx
      Percentage for Dwarves: xx.xx

**Example Console Output:**

```sh

      Winner: FirstName LastName
      With [WINNING_PARTY_VOTE_TTL] votes ([WINNING_PARTY_VOTES_PERCENT] %)
      out of [REGISTERED_VOTERS_TTL], the [WINNING_PARTY_NAME_PLURAL] are
      the winners!

      Congratulations [WINNING_CANDIDATE.name] - You are the new president!
      ----------------------------
           STATISTICS
      ----------------------------
      Total Voter Base: REGISTERED_VOTERS_TTL
      Votes for Elves: n
      Votes for Dwarves: n
      Percentage for Elves: xx.xx
      Percentage for Dwarves: xx.xx
```

### Design choices

- A: one data file, already_voted.txt, for names, parties, times, counts, and
   last voter (chosen)
- B: separate vote files per party plus a last-voter file
- A: one write per vote, one source of truth, nothing to get out of sync.
- B: keeps party files apart but adds a second write that can fail halfway.

**Known trade-off:** names are linked to parties, so the ballot is not secret.
The tie rule needs that link.

### Hand trace (TTL = 4)

- Ordinary: file empty, "Abe Manley Vagoda", choice "a" -> one new line:
  "Saturday, November 28, 2026 | 7:47 PM | <epoch> | Abe Manley Vagoda | Elf"
  count 1 != 4, program ends.

- Failure: "Abe Vagoda" x4 -> 4 rejections, lockout, no files change.

- Tie: Elf 2, Dwarf 2, last voter's party is Dwarf -> Dwarves lose,
  Elves win with 2 votes (50.00 %) out of 4.

### Deferred (after the main program works)

- **Cheat code:** if the final voter is "Rumplestiltskin", Dwarves win and
  the notice is appended only when it changed the outcome. Apply it
  inside declareWinner() BEFORE writing the file.

- **Fraud log:** date-time (dddd, MMMM D, YYYY | h:mm A) first column, full
  name second, " | " delimiter, written when a voter is locked out.

- **join(delim, vector)** helper if it will be used in more than one place.