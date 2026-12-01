# 🛠️ Compile Skeleton


- **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
- **Assignment:** Week 15 — Capstone Preparation: Architecture, Integration, Documentation, and Demonstration
- **Author:** Eric L. Hepperle
- **Program:** Simple Election Simulator
- **Updated:** 2026-11-29, 6:25 PM CST


***


> Source file: `election_skeleton.cpp` (delivered alongside this document). It is your skeleton with minimal changes.

## ✅ 1. Compile Status

Compiled with `g++ -std=c++17 -Wall -Wextra -pedantic` (g++ 15.2.0). No errors. The only warnings are "unused parameter" from the stub functions. A smoke run with the input `Abe Vagoda` printed the banners, the menu placeholder, and "Vote recorded!".

## 🔧 2. Changes From Your Last Version

- `getTotalVotes` now returns `int`, and the stub returns `0`. This fixes the bool-versus-4 comparison.
- `voteEpoch` is initialized to `0`.
- The prototype comments and the long TODO text were shortened. Header comment trimmed.
- Logic is otherwise unchanged. Known issues are listed below, not fixed, so the file still matches your design notes.

## 🐞 3. Known Issues (not fixed on purpose)

| Issue | Plan |
|---|---|
| `cin >> fullName` reads one word | Use `getline` |
| `currentUser` built before the name is read | Build after validation |
| `castVote` returns `true` on invalid input | Return `false` in an `else` |
| `users` never loaded | Add `loadVoters` |
| `cin >> voteChoice` accepts "AB" | Read a `string`, require length 1 |
| No retry or lockout | Add `MAX_TRIES` loops |

## 💻 4. Source

```cpp
/**
 * @brief Election Simulator - Week 15 compile skeleton (CIS-251).
 * @author Eric L. Hepperle
 * @date 2026-11-29
 * @version 1.02
 * @ai_use Design reviewed with AI; see 07_AI_Studio_Review.md
 */

#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
#include <fstream>
#include <vector>
#include <algorithm>
using namespace std;

class User
{
private:
  string fullName = "";
  string party = "";
  bool alreadyVoted = false;
  long voteEpoch = 0;
  string dateVotedStr;
  string timeVotedStr;

public:
  User(string name = "")
  {
    fullName = name;
  }

  // Stores the vote in the User object
  bool castVote(char choice)
  {
    if (choice == 'A' || choice == 'a')
    {
      party = "Elves";
    }
    else if (choice == 'B' || choice == 'b')
    {
      party = "Dwarves";
    }
    return true;
  }

  // Persist User object to disk / file
  bool recordVote(string filename)
  {
    // TODO: Add vote file writing code
    cout << "Vote recorded!\n";
    return true;
  }
};

// Global Vars
string votesRecordFilename = "votes_recorded.txt";

// Constants
const int VOTER_BASE_TTL = 4;

// Function Prototypes
void displayWelcome();
bool isValidName(string name);
bool hasVoted(const vector<User> &users, string name);
void displayMenu();
int getTotalVotes(string filename);
bool declareWinner();
void displayClose();

int main()
{
  string fullName;
  User currentUser;
  vector<User> users;
  char voteChoice; // A or B

  displayWelcome();

  cout << "Please enter your name (First Last): ";
  if (!(cin >> fullName))
  {
    cout << "Error: name must be a string\n";
    return 1;
  }

  if (!(isValidName(fullName)))
  {
    cout << "Error: the name is not valid\n";
    return 1;
  }

  cout << "Thank you " << fullName << ". Please wait while we check your status...\n\n";

  if (hasVoted(users, fullName))
  {
    cout << "Sorry, our records show you've already voted.\n";
    return 1;
  }

  displayMenu();

  if (!(cin >> voteChoice))
  {
    cout << "Error: votechoice must be either A or B\n";
    return 1;
  }

  currentUser.castVote(voteChoice);
  currentUser.recordVote(votesRecordFilename);

  if (getTotalVotes(votesRecordFilename) == VOTER_BASE_TTL)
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

bool isValidName(string name)
{
  // TODO: length check and two-word check
  return true;
}

bool hasVoted(const vector<User> &users, string name)
{
  // TODO: search users vector for name
  return false;
}

void displayMenu()
{
  cout << "\n******** MENU **********************\n";
  cout << "MENU GOES HERE\n";
}

// Returns: 0 = file missing; N = number of valid lines; -1 = malformed/unreadable
int getTotalVotes(string filename)
{
  // TODO: count lines in the file
  cout << "Getting total votes code goes here ...\n";
  return 0;
}

bool declareWinner()
{
  // TODO: count each party, apply tie rule, write results
  return true;
}

void displayClose()
{
  cout << "\n******** END PROGRAM ***************\n";
}
```

## 🗺️ 5. Skeleton-to-Plan Map

| Plan item | In skeleton |
|---|---|
| Class with private state and constructor | `User` |
| Collection | `vector<User> users` |
| Menus and banners | `displayWelcome`, `displayMenu`, `displayClose` |
| Persistence | `recordVote`, `getTotalVotes` (stubs) |
| Validation | `isValidName` (stub) |
| Search | `hasVoted` (stub) |
| Decision and loops | Retry loops not yet added |
