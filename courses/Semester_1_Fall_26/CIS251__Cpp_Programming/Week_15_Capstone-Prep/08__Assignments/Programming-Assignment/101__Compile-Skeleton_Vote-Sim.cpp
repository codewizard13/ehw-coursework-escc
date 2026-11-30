/**
 * @brief Election Simulator — Week 15 C++ programming assignment:
 *        Capstone Preparation: Architecture, Integration, Documentation,
 *          and Demonstration.
 *
 * @course ESCC, CIS-251 - C++ Programming
 * @assignment Week 15 Programming Assignment
 * @lesson_focus Capstone Prep: Architecture, Integration, Documentation,
 *     and Demonstration.
 *
 * @instructions Final Project Milestone: submit project requirements,
 *     pseudocode, class/function plan, file-persistence plan, and a test plan.
 *     Build a small compiling skeleton using only C++ concepts previously
 *     taught. Use AI Studio to review the plan, then document what you
 *     accepted/rejected. This milestone prepares the final project; it does
 *     not add new technical requirements.
 *
 * @status WIP - Continuing the Compile Skeleton, but redoing more closely to
 *     my handwritten notes.
 *
 * @author Eric L. Hepperle
 * @date 2026-11-29
 * @updated --
 * @version 1.01
 *
 * @see https://github.com/codewizard13
 */

#include <iostream>
#include <string>
#include <ctime>
#include <iomanip>
#include <fstream>
#include <vector>
#include <algorithm>
using namespace std;

// TODO: User class
class User
{
private:
  string fullName = "";
  string party = "";
  bool alreadyVoted = false; // assume they haven't voted yet
  ctime voteEpoch;
  string dateVotedStr;
  string timeVotedStr;

  User(string name)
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
  bool recordVote(User user)
  {
    //TODO: Add vote file writing code
    cout << "Vote recorded!\n";
    return true;
  }
};

// Global Vars
string votesRecordFilename = "votes_recorded.txt";

// Constants
const int VOTER_BASE_TTL = 4;

// Function Prototypes (optional)
void displayWelcome();
bool isValidName(string name);

bool hasVoted(vector<User> &users, string name);

void displayMenu();

bool recordVote(User user);

void displayClose();

int main()
{

  // Declare variables
  string fullName;

  // MAYBE: Should rename to recordedVotes for clarity?
  //    I called it users, but lexically it makes more sense to load each line from the input file `votes_recorded.txt` into a vector/array/list called votesRecorded, right?? But, then again, design-wise, I think it makes sense to keep it a vector of Users. The naming is bothing me as imprecise.
  vector<User> users;
  string voteChoice;

  displayWelcome();

  // Ask user for name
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

  // Thank user and tell them you are getting everyting ready.
  cout << "Thank you " << fullName << ". Please wait while we check your status...\n\n";

  // Now check if they've voted, haystack-needle approach
  if (hasVoted(users, fullName))
  {
    cout << "Sorry, our records show you've already voted.\n";
    return 1;
  }

  displayMenu();

  // Receive vote choice, validate, and process???
  if (!(cin >> voteChoice))
  {
    cout << "Error: votechoice must be either A or B\n";
    return 1;
  }

  // If we've made it this far, cast and record the vote
  User.castVote();
  User.recordVote(votesRecordFilename);

  // If total number of voters matches voter base count,
  //  then declare winner.
  if ()

    // Thank the user for voting and end the program.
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

  // TODO: Check if name is less than 250 chars

  // TODO: Check if name is two strings separated by a space,
  // MAYBE: Do the C++ 101 VERSION of string parsing? Does that use <algorithm>?? In PHP it would be like explode(" ", name).

  return true;
}

bool hasVoted(const vector<User> &users, string name)
{

  // TODO: Search users vector for name -> if match, return TRUE

  return false;
}

void displayMenu()
{
  cout << "\n******** MENU **********************\n";
  cout << "MENU GOES HERE\n";
}

void displayClose()
{
  cout << "\n******** END PROGRAM ***************\n";
}