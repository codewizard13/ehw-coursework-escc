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
 * @status WIP - Building the Compile Skeleton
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

//TODO: User class
class User {};

//TODO: Global Vars

//TODO: Constants

//TODO: Function Prototypes (optional)
void displayWelcome();
void displayMenu();
bool castVote(string party);
bool recordVote(User user);
void displayClose();

int main() {

  displayWelcome();

  // Ask user for name

  displayMenu();

  displayClose();
  return 0;
}

void displayWelcome() {
  cout << "\n******** START PROGRAM *************\n";
  cout << "Welcome!\n";
}

void displayMenu() {
  cout << "\n******** MENU **********************\n";
  cout << "MENU GOES HERE\n";
}

// Stores the vote in the User object
bool castVote(string party) {
  return true;
}

// Persist User object to disk / file
bool recordVote(User user) {
  return true;
}

void displayClose() {
  cout << "\n******** END PROGRAM ***************\n";
}