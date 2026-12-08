/**
 * @brief Election Simulator — Week 16 C++ programming assignment:
 *         Capstone: The Object-Oriented Logic & Architecture Challenge.
 *
 * @course ESCC, CIS-251 - C++ Programming
 * @assignment Week 16 Programming Assignment
 * @lesson_focus Capstone: The Object-Oriented Logic & Architecture Challenge.
 *
 * @instructions: Identify a real problem, decide how it should be solved, and
 *     document your reasoning before AI generates code. Use Google AI Studio
 *     as your coding assistant. You may ask it to write most or all
 *     implementation code, but you must understand, test, and explain every
 *     submitted part. A program you cannot explain does not
 *     demonstrate mastery.
 *
 * @description: [ADD description here ... election simulator ... yada, yada ...]
 *
 * @status WIP - Starting from compile skeleton.
 *
 * @author Eric L. Hepperle
 * @date 2026-12-06
 * @updated --
 * @version 1.0
 *
 * @ai_use Design reviewed with AI; see 07_AI_Studio_Review.md
 *
 * @see https://github.com/codewizard13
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
    cout << "Vote recorded to " << filename << "!\n";
    return true;
  }
};

// Global Vars
string votesRecordFilename = "votes_recorded.txt";

// Constants
const int VOTER_BASE_TOTAL = 4;
const int MAX_TRIES = 4;
const int MAX_NAME_LENGTH = 250;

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

/* ------------ MAIN ---------------  */

int main()
{
  string firstName, lastName, fullName, choiceText;
  char voteChoice = '\0'; // init to nullchar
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

  // If we have a valid name then build fullname
  fullName = firstName + " " + lastName;

  // Instantiate current user by fullname
  User currentUser(fullName);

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
  if (totalVotes == VOTER_BASE_TOTAL)
  {
    declareWinner();
  }

  displayClose();
  return 0;
}

/* ----------- FUNCTIONS -----------  */

void displayWelcome()
{
  cout << "\n************* START PROGRAM **************\n";
  cout << "*                                        *\n";
  cout << "*  Welcome! Election Simulator is ready. *\n";
  cout << "*                                        *\n";
  cout << "------------------------------------------\n";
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
  // TODO: 2+ chars, no spaces, no '|', length <= MAX_NAME_LENGTH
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
