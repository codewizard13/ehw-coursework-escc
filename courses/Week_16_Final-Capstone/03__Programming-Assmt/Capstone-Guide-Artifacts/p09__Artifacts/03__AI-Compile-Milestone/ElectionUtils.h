#ifndef ELECTION_UTILS_H
#define ELECTION_UTILS_H

#include "SystemMessage.h"
#include "User.h"

#include <string>
#include <vector>

std::string trim(const std::string& text, const std::string& charsToTrim);
std::string toLowerStr(const std::string& text);
bool readLine(const std::string& prompt, std::string& text);

bool isValidNamePart(const std::string& part, int minLen, int maxLen);
bool isValidFullName(const std::string& first, const std::string& last);

bool isMalformedFile(const std::vector<std::string>& lines,
                     int& outCode,
                     std::string& outIncidentType,
                     std::string& outDetails);
void loadVoteRecordsFile(const std::string& filename, std::vector<User>& users);

bool logSecurityEvent(const std::string& logFilename,
                      const std::string& incidentType,
                      const std::string& details);

bool hasVoted(const std::vector<User>& users, const std::string& fullName);
void declareWinner(const std::vector<User>& users,
                   const std::vector<SystemMessage>& systemMessages);
void displayAdminFileView(const std::string& votesFilename,
                          const std::string& logFilename,
                          const std::vector<SystemMessage>& systemMessages);

#endif