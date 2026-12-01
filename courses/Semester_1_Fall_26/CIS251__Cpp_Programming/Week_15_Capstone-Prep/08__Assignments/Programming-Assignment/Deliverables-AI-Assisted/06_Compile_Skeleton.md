# 🛠️ Compile Skeleton


- **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
- **Assignment:** Week 15 — Capstone Preparation: Architecture, Integration, Documentation, and Demonstration
- **Author:** Eric L. Hepperle
- **Program:** Simple Election Simulator
- **Updated:** 2026-11-30, 7:37 PM CST


***

## 📌 Document Purpose

This document contains the current compiling skeleton and its compile evidence. The skeleton has the full program flow with working menus and input handling, and stubs where later increments will add file and validation code. The same code is in `election_skeleton.cpp`.


## ✅ 1. Compile Evidence

Compiled with `g++ -std=c++17 -Wall -Wextra -pedantic` (g++ 15.2.0). No errors. The only warnings are "unused parameter" from stub functions. Smoke runs:

- Input `Abe`, `Vagoda`, `A`: banners, menu, "Vote recorded!", and the end banner print, exit code 0.
- Input `Abe`, `Vagoda`, `AB`: prints "Error: vote choice must be either A or B".

## 🔧 2. Changes in Version 1.03

- Name is read as `firstName` and `lastName` with `getline`, then joined into `fullName`.
- `readLine` helper prompts and reads one line.
- `currentUser` is created only after both name parts pass `isValidName`.
- `loadUsers` added. It runs after name validation.
- `castVote` returns `true` in both branches after assigning `party`, and `false` at the end.
- The choice is read with `getline` and must be one character.
- `getTotalVotes` returns `int`, and `main` checks for `-1` before comparing to `VOTER_BASE_TTL`.
- `voteEpoch = 0`, `dateVotedStr = ""`, `timeVotedStr = ""` are initialized.
- Getters added to `User`. `MAX_TRIES` and `MAX_NAME_LEN` added. `<sstream>` included.
- `displayMenu` now lists both parties.
- A comment marks where `sortUsersByEpoch` will go later.

## 💻 3. Source

```cpp
/**
 * @brief Election Simulator - Week 15 compile skeleton (CIS-251).
 * @author Eric L. Hepperle
 * @date 2026-11-30
 * @version 1.03
 * @ai_use Design reviewed with AI; see 07_AI_Studio_Review.md
 */

#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <vector>
#include <algorithm>
using namespace std;

class User
{
private:
  string fullName = "";
  string party = "";
  bool alreadyVoted = false; // assume they haven't voted yet
  long voteEpoch = 0;        // 0 = no vote time yet
  string dateVotedStr = "";
  string timeVotedStr = "";

public:
  User(string name = "")
  {
    fullName = name;
  }

  string getFullName() const { return fullName; }
  string getParty() const { return party; }
  long getEpoch() const { return voteEpoch; }

  // Stores the vote in the User object
  bool castVote(char choice)
  {
    // TODO: also set alreadyVoted, voteEpoch, dateVotedStr, timeVotedStr
    if (choice == 'A' || choice == 'a')
    {
      party = "Elves";
      return true;
    }
    else if (choice == 'B' || choice == 'b')
    {
      party = "Dwarves";
      return true;
    }
    return false;
  }

  // Persist User object to disk / file
  bool recordVote(string filename)
  {
    // TODO: append one line: date|time|epoch|name|party
    cout << "Vote recorded!\n";
    return true;
  }
};

// Global Vars
string votesRecordFilename = "votes_recorded.txt";

// Constants
const int VOTER_BASE_TTL = 4;
const int MAX_TRIES = 4;
const int MAX_NAME_LEN = 250;

// Function Prototypes
void displayWelcome();
bool readLine(const string &prompt, string &text);
bool isValidName(const string &name);
bool loadUsers(const string &filename, vector<User> &users);
bool hasVoted(const vector<User> &users, string name);
void displayMenu();
int getTotalVotes(string filename);
bool declareWinner();
void displayClose();
// LATER: void sortUsersByEpoch(vector<User> &users);

int main()
{
  string firstName, lastName, fullName, choiceText;
  char voteChoice = '\0'; // A or B
  vector<User> users;

  displayWelcome();

  // Ask user for name: two separate lines, joined into fullName
  if (!readLine("Please enter your first name: ", firstName) ||
      !readLine("Please enter your last name: ", lastName))
  {
    cout << "Error: could not read your name\n";
    return 1;
  }

  if (!isValidName(firstName) || !isValidName(lastName))
  {
    cout << "Error: the name is not valid\n";
    return 1;
  }

  fullName = firstName + " " + lastName;
  User currentUser(fullName); // only after the name is valid

  cout << "Thank you " << fullName << ". Please wait while we check your status...\n\n";

  if (!loadUsers(votesRecordFilename, users))
  {
    cout << "Error: could not read the voter records\n";
    return 1;
  }

  if (hasVoted(users, fullName))
  {
    cout << "Sorry, our records show you've already voted.\n";
    return 1;
  }

  displayMenu();

  if (!readLine("Enter A or B: ", choiceText) || choiceText.size() != 1)
  {
    cout << "Error: vote choice must be either A or B\n";
    return 1;
  }
  voteChoice = choiceText[0];

  if (!currentUser.castVote(voteChoice))
  {
    cout << "Error: vote choice must be either A or B\n";
    return 1;
  }

  if (!currentUser.recordVote(votesRecordFilename))
  {
    cout << "Your vote could not be recorded.\n";
    return 1;
  }

  int totalVotes = getTotalVotes(votesRecordFilename);
  if (totalVotes == -1)
  {
    cout << "Error: the voter records are damaged\n";
    return 1;
  }
  if (totalVotes == VOTER_BASE_TTL)
  {
    declareWinner();
  }

  displayClose();
  return 0;
}

void displayWelcome()
{
  cout << "\n******** START PROGRAM *************\n";
  cout << "Welcome!\n";
}

// Prompts, then reads one whole line. Returns false if input ended.
bool readLine(const string &prompt, string &text)
{
  cout << prompt;
  if (getline(cin, text))
  {
    return true;
  }
  return false;
}

// Checks ONE name part (first or last)
bool isValidName(const string &name)
{
  // TODO: 2+ chars, no spaces, no '|', length <= MAX_NAME_LEN
  return true;
}

// Fills users from the file. Missing file = empty list = true.
bool loadUsers(const string &filename, vector<User> &users)
{
  // TODO: read each line, split on '|', build User objects
  return true;
}

bool hasVoted(const vector<User> &users, string name)
{
  // TODO: case-insensitive search with find_if
  return false;
}

void displayMenu()
{
  cout << "\n******** MENU **********************\n";
  cout << "A) Elves\n";
  cout << "B) Dwarves\n";
}

// Returns: 0 = file missing/empty; N = number of valid lines; -1 = malformed/unreadable
int getTotalVotes(string filename)
{
  // TODO: count lines in the file
  cout << "Getting total votes code goes here ...\n";
  return 0;
}

bool declareWinner()
{
  // TODO: elves > dwarves -> Elves win; dwarves > elves -> Dwarves win;
  //       tie -> party of the second-to-last voter (by epoch) wins
  return true;
}

void displayClose()
{
  cout << "\n******** END PROGRAM ***************\n";
}
```

## 🗺️ 4. Skeleton-to-Plan Map

| Plan item | In skeleton |
|---|---|
| Class with private state, constructor, getters | `User` |
| Collection | `vector<User> users` |
| Safe line input | `readLine` |
| Menus and banners | `displayWelcome`, `displayMenu`, `displayClose` |
| Persistence | `loadUsers`, `recordVote`, `getTotalVotes` (stubs) |
| Validation | `isValidName` (stub) |
| Search | `hasVoted` (stub) |
| Winner | `declareWinner` (stub) |
| Retry loops, sorting by epoch | Added in later increments, see `03_Class_and_Function_Plan.md` |
