## 📊 Pseudocode Algorithm

# WEEK 15 PROGRAMMING ASSIGNMENT — Capstone Preparation: Architecture, Integration, Documentation, and Demonstration

### Purpose/what I chose??and why: 

### 🏗️ Define the Class and Units

Declare?Define REGISTERED_VOTERS_TTL as const int

Define user as a struct class

Display welcome banner

Ask user for their fullname (no initials)
Recive the fullname input (with spaces, like "First Middle Last"). Max 250 char
Thank the user and let them know you are checking their name against the list of those who've already voted
Load the "already_voted.txt" list into a vector of Users
Search the `alreadyVoted<Users>` vector using `<algorithm???>`
- If userFullname already exists in there,
    Display message: "Sorry, but our records show you have already voted"
    End program
Otherwise, Begin receiving and recording their vote

Display Menu like
    "Please choose a candidate:"
    "A) Elvis Everton (Party: Elf)
    "B) Denny Dwarfman (Party: Dwarf)

If A,
    write name to "votes_for_elves.txt" and "already_voted.txt"

If B,
    write name to "votes_for_dwarves.txt" and "already_voted.txt"

If `recordVote(user)` true,
    Thank user with mesage and end program

Increment
If `REGISTERED_VOTERS_TTL` equals `count(alreadyVoted<Users>)`,
    End election and report results

declareWinner():
    Write winner to "election_results.txt"
    Note: THIS file can only be opened as readonly after the winner has been declared

`election_results.txt content layout/format:`

```
Winner: FirstName LastName
----------------------------
     STATISTICS
----------------------------
Total Voter Base: REGISTERED_VOTERS_TTL
Votes for Elves: int getVotesForParty(string party="Elf") (case insensitive)
Votes for Dwarves: int getVotesForParty(string party="Dwarf") (case insensensitve)
Percentage for Elves: [double 2 decimal precision]
Percentage for Dwarves: [double 2 decimal precision]
```


reportResults()
    Read the "election_results.txt" file into an array or string or vector (whichever makes sense for the following steps)
    

Cheatcode:
    If the final user is named "Rumplestiltskin",
        Then declare the dwarves the winner, even if the elves were the actual winner
        Append to "election_results.txt":

        "CHEATCODE 'Rumplestiltskin' APPLIED: Election stolen from Elves and given to Dwarves"
        (but don't write that if dwarves won fair and square, only if the cheatcode was applied in the final user, so if there is a voter base total of 10, that would be the 10th user, 20 the 20th user and so on)


### 🏁 Finish

18. Display the end-program message and end the program.



Rules:
    - No party affiliation required to vote
    - Validate everything, and use defensive programming with guard clauses, but only within the concepts learned in CIS251
    - One vote allowed per user
    - Registered voters will be even to ensure no decimal division?? (maybe this isn't practical if I want to give statistics??)
    - IMPORTANT: We will NOT let regular users know how many registered voters there are, nor how many have already voted -- those will private to prevent gaming the system

Optional (don't implement if they add extreme extra complexity):
    CYBERSECURITY MEASURES / INFOSEC
    - If the same user attempts to vote multiple times, on the 3rd attempt, write their name to a possible fraud log including the date with CTIME