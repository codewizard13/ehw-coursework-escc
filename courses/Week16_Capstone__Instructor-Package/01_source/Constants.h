#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <string>

// These are all unsigned because they cannot be negative
constexpr unsigned int MIN_NAME_PART_LENGTH = 2;
constexpr unsigned int MAX_FIRST_NAME_LENGTH = 20;
constexpr unsigned int MAX_LAST_NAME_LENGTH = 40;
constexpr unsigned int MAX_FULL_NAME_LENGTH = 61;
constexpr unsigned int VOTER_BASE_TOTAL = 4;
constexpr unsigned int MAX_TRIES = 3;

const std::string VOTES_RECORD_FILENAME = "votes_recorded.txt";
const std::string SECURITY_LOG_FILENAME = "security_log.txt";

#endif