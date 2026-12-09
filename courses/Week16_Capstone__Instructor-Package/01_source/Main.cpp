/**
 * @brief Election Simulator — Week 16 C++ programming assignment:
 *        Capstone: The Object-Oriented Logic & Architecture Challenge.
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
 * @description: Implements the single-run console entry point for the Elves vs.
 *     Dwarves election simulator. Orchestrates centralized SystemMessage lookups
 *     (100-107, 150-159, 500-506), voter name and ballot validation with up to
 *     MAX_TRIES (3) retries, strictly read-only admin file inspection, single-pass
 *     loading of votes_recorded.txt into a vector<User> cache, duplicate and
 *     file-integrity incident logging to security_log.txt, verified append-only
 *     vote persistence, automatic election closure at VOTER_BASE_TOTAL, and
 *     majority winner declaration (intended second-to-last tie-breaker is
 *     currently non-functional; see @known_issues).
 *
 * @purpose: Provides a tamper-evident, rule-enforced console voting workflow that
 *     demonstrates object-oriented encapsulation (User, SystemMessage,
 *     MalformedFileException), strict input and file validation, centralized
 *     messaging, and persistent audit logging in standard C++17.
 *
 * @status Ready for grading submission — Core voting, validation, admin view,
 *     and security/file persistence features preserved; second-to-last
 *     tie-breaker feature is known broken and left as-is due to deadline.
 *
 * @build_command 
 *  g++ -std=c++17 -Wall -Wextra -pedantic Main.cpp User.cpp ElectionUtils.cpp
 *    SystemMessage.cpp -o election
 * 
 * @known_issues The second-to-last voter tie-breaker feature does not work
 *     and is intentionally left unresolved in this submission so the remaining
 *     working functionality can be handed in on time.
 *
 * @author Eric L. Hepperle
 * @date 2026-12-06
 * @updated 2026-12-08
 * @version 1.0
 *
 * @ai_use Blueprint ambiguities resolved and multi-file C++17 implementation
 *     (Constants.h, SystemMessage.h/.cpp, User.h/.cpp, ElectionUtils.h/.cpp,
 *     Main.cpp) generated with Google AI Studio assistant based on the
 *     author's approved specification; see 07_AI_Studio_Review.md. Submitted
 *     with known tie-breaker limitation noted above.
 *
 * @see https://github.com/codewizard13
 */



#include "Constants.h"
#include "ElectionUtils.h"
#include "SystemMessage.h"
#include "User.h"

#include <iostream>
#include <string>
#include <vector>

int main() {
    const std::vector<SystemMessage> systemMessages = buildSystemMessages();

    std::cout << getSystemMessage(systemMessages, 100) << "\n";

    std::string firstName;
    bool firstValid = false;
    for (unsigned int attempt = 1; attempt <= MAX_TRIES; ++attempt) {
        std::string rawFirst;
        if (!readLine(getSystemMessage(systemMessages, 101), rawFirst)) {
            std::cout << getSystemMessage(systemMessages, 158) << "\n";
            return 0;
        }

        firstName = trim(rawFirst, " \t");
        if (toLowerStr(firstName) == "admin") {
            displayAdminFileView(VOTES_RECORD_FILENAME, SECURITY_LOG_FILENAME, systemMessages);
            return 0;
        }

        if (isValidNamePart(firstName, MIN_NAME_PART_LENGTH, MAX_FIRST_NAME_LENGTH)) {
            firstValid = true;
            break;
        }

        std::cout << getSystemMessage(systemMessages, 103) << "\n";
    }

    if (!firstValid) {
        std::cout << getSystemMessage(systemMessages, 104) << "\n";
        return 0;
    }

    std::string lastName;
    bool lastValid = false;
    for (unsigned int attempt = 1; attempt <= MAX_TRIES; ++attempt) {
        std::string rawLast;
        if (!readLine(getSystemMessage(systemMessages, 102), rawLast)) {
            std::cout << getSystemMessage(systemMessages, 158) << "\n";
            return 0;
        }

        lastName = trim(rawLast, " \t");
        if (isValidFullName(firstName, lastName)) {
            lastValid = true;
            break;
        }

        std::cout << getSystemMessage(systemMessages, 103) << "\n";
    }

    if (!lastValid) {
        std::cout << getSystemMessage(systemMessages, 104) << "\n";
        return 0;
    }

    const std::string fullName = firstName + " " + lastName;

    std::vector<User> users;
    try {
        loadVoteRecordsFile(VOTES_RECORD_FILENAME, users);
    } catch (const MalformedFileException& e) {
        if (!logSecurityEvent(SECURITY_LOG_FILENAME, e.getIncidentType(), e.what())) {
            std::cout << getSystemMessage(systemMessages, 157) << "\n";
            return 1;
        }
        std::cout << getSystemMessage(systemMessages, 155) << "\n";
        return 1;
    }

    if (users.size() >= static_cast<std::size_t>(VOTER_BASE_TOTAL)) {
        std::cout << getSystemMessage(systemMessages, 152) << "\n";
        declareWinner(users, systemMessages);
        return 0;
    }

    if (hasVoted(users, fullName)) {
        if (!logSecurityEvent(SECURITY_LOG_FILENAME, "DUPLICATE_VOTE_ATTEMPT", fullName)) {
            std::cout << getSystemMessage(systemMessages, 157) << "\n";
            return 1;
        }
        std::cout << getSystemMessage(systemMessages, 105) << "\n";
        return 0;
    }

    User currentVoter(fullName);
    bool ballotAccepted = false;
    for (unsigned int attempt = 1; attempt <= MAX_TRIES; ++attempt) {
        std::string rawBallot;
        if (!readLine(getSystemMessage(systemMessages, 106), rawBallot)) {
            std::cout << getSystemMessage(systemMessages, 158) << "\n";
            return 0;
        }

        const std::string trimmedBallot = trim(rawBallot, " \t");
        if (trimmedBallot.size() == 1 && currentVoter.castVote(trimmedBallot[0])) {
            ballotAccepted = true;
            break;
        }

        std::cout << getSystemMessage(systemMessages, 107) << "\n";
    }

    if (!ballotAccepted) {
        std::cout << getSystemMessage(systemMessages, 150) << "\n";
        return 0;
    }

    const unsigned int nextId = static_cast<unsigned int>(users.size()) + 1;
    if (!currentVoter.recordVote(VOTES_RECORD_FILENAME, nextId)) {
        if (!logSecurityEvent(SECURITY_LOG_FILENAME, "WRITE_FAILURE", fullName)) {
            std::cout << getSystemMessage(systemMessages, 157) << "\n";
            return 1;
        }
        std::cout << getSystemMessage(systemMessages, 156) << "\n";
        return 1;
    }

    users.push_back(currentVoter);
    std::cout << getSystemMessage(systemMessages, 151) << currentVoter.getParty() << "\n";

    if (users.size() == static_cast<std::size_t>(VOTER_BASE_TOTAL)) {
        std::cout << getSystemMessage(systemMessages, 152) << "\n";
        declareWinner(users, systemMessages);
    }

    return 0;
}