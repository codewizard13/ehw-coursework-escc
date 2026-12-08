#include "ElectionUtils.h"
#include "Constants.h"

#include <cctype>
#include <cerrno>
#include <ctime>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>

namespace {

std::vector<std::string> splitPipeFields(const std::string& line) {
    std::vector<std::string> fields;
    std::size_t start = 0;
    while (true) {
        std::size_t pos = line.find('|', start);
        if (pos == std::string::npos) {
            fields.push_back(line.substr(start));
            break;
        }
        fields.push_back(line.substr(start, pos - start));
        start = pos + 1;
    }
    return fields;
}

bool parseStrictUnsignedInt(const std::string& text, unsigned int& outValue) {
    if (text.empty()) {
        return false;
    }
    unsigned long long accum = 0;
    for (char ch : text) {
        if (!std::isdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
        accum = accum * 10ULL + static_cast<unsigned long long>(ch - '0');
        if (accum > std::numeric_limits<unsigned int>::max()) {
            return false;
        }
    }
    outValue = static_cast<unsigned int>(accum);
    return true;
}

bool parseStrictNonNegativeLong(const std::string& text, long& outValue) {
    if (text.empty()) {
        return false;
    }
    unsigned long long accum = 0;
    const unsigned long long maxVal =
        static_cast<unsigned long long>(std::numeric_limits<long>::max());
    for (char ch : text) {
        if (!std::isdigit(static_cast<unsigned char>(ch))) {
            return false;
        }
        accum = accum * 10ULL + static_cast<unsigned long long>(ch - '0');
        if (accum > maxVal) {
            return false;
        }
    }
    outValue = static_cast<long>(accum);
    return true;
}

bool logFileNeedsLeadingNewline(const std::string& filename) {
    std::ifstream in(filename, std::ios::binary | std::ios::in);
    if (!in.is_open()) {
        return false;
    }
    in.seekg(0, std::ios::end);
    std::streampos fileSize = in.tellg();
    if (fileSize <= 0) {
        return false;
    }
    in.seekg(-1, std::ios::end);
    char lastChar = '\0';
    in.get(lastChar);
    return in.good() && lastChar != '\n';
}

bool isChronologicallyAfter(const User& lhs, const User& rhs) {
    if (lhs.getVoteEpoch() != rhs.getVoteEpoch()) {
        return lhs.getVoteEpoch() > rhs.getVoteEpoch();
    }
    return lhs.getId() > rhs.getId();
}

void printRawFileReadOnly(const std::string& filename,
                          int unreadableCode,
                          const std::vector<SystemMessage>& systemMessages) {
    errno = 0;
    std::ifstream in(filename);
    if (!in.is_open()) {
        if (errno == ENOENT) {
            std::cout << filename << ": []\n";
        } else {
            std::cout << getSystemMessage(systemMessages, unreadableCode)
                      << ": " << filename << "\n";
        }
        return;
    }

    std::cout << filename << ":\n";
    std::string line;
    bool hasLines = false;
    while (std::getline(in, line)) {
        hasLines = true;
        std::cout << line << "\n";
    }
    if (!hasLines) {
        std::cout << "[]\n";
    }
}

}  // namespace

std::string trim(const std::string& text, const std::string& charsToTrim) {
    const std::size_t first = text.find_first_not_of(charsToTrim);
    if (first == std::string::npos) {
        return "";
    }
    const std::size_t last = text.find_last_not_of(charsToTrim);
    return text.substr(first, last - first + 1);
}

std::string toLowerStr(const std::string& text) {
    std::string result = text;
    for (char& ch : result) {
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    }
    return result;
}

bool readLine(const std::string& prompt, std::string& text) {
    std::cout << prompt;
    if (!std::getline(std::cin, text)) {
        return false;
    }
    return true;
}

bool isValidNamePart(const std::string& part, int minLen, int maxLen) {
    const int len = static_cast<int>(part.size());
    if (len < minLen || len > maxLen) {
        return false;
    }

    int hyphenCount = 0;
    for (int i = 0; i < len; ++i) {
        const unsigned char ch = static_cast<unsigned char>(part[i]);
        if (std::isalpha(ch)) {
            continue;
        }
        if (part[i] == '-') {
            if (i == 0 || i == len - 1) {
                return false;
            }
            ++hyphenCount;
            if (hyphenCount > 1) {
                return false;
            }
            continue;
        }
        return false;
    }
    return true;
}

bool isValidFullName(const std::string& first, const std::string& last) {
    if (!isValidNamePart(first, MIN_NAME_PART_LENGTH, MAX_FIRST_NAME_LENGTH)) {
        return false;
    }
    if (!isValidNamePart(last, MIN_NAME_PART_LENGTH, MAX_LAST_NAME_LENGTH)) {
        return false;
    }
    const std::size_t joinedLength = first.size() + 1 + last.size();
    return joinedLength <= static_cast<std::size_t>(MAX_FULL_NAME_LENGTH);
}

bool isMalformedFile(const std::vector<std::string>& lines,
                     int& outCode,
                     std::string& outIncidentType,
                     std::string& outDetails) {
    for (std::size_t i = 0; i < lines.size(); ++i) {
        if (trim(lines[i], " \t\r").empty()) {
            outCode = 501;
            outIncidentType = "BLANK_LINE";
            outDetails = "Line " + std::to_string(i + 1);
            return true;
        }
    }

    if (lines.size() > static_cast<std::size_t>(VOTER_BASE_TOTAL)) {
        outCode = 505;
        outIncidentType = "VOTER_BASE_OVERFLOW";
        outDetails = std::to_string(lines.size());
        return true;
    }

    std::vector<std::string> seenNamesLower;
    for (std::size_t i = 0; i < lines.size(); ++i) {
        const unsigned int expectedId = static_cast<unsigned int>(i + 1);
        const std::vector<std::string> fields = splitPipeFields(lines[i]);
        if (fields.size() != 6) {
            outCode = 501;
            outIncidentType = "WRONG_FIELD_COUNT";
            outDetails = "Line " + std::to_string(expectedId);
            return true;
        }

        for (const std::string& field : fields) {
            if (field.empty()) {
                outCode = 502;
                outIncidentType = "EMPTY_FIELD";
                outDetails = "Line " + std::to_string(expectedId);
                return true;
            }
        }

        unsigned int parsedId = 0;
        if (!parseStrictUnsignedInt(fields[0], parsedId) ||
            parsedId != expectedId ||
            parsedId < 1 ||
            parsedId > static_cast<unsigned int>(VOTER_BASE_TOTAL)) {
            outCode = 502;
            outIncidentType = "INVALID_ID";
            outDetails = "Line " + std::to_string(expectedId) + ": " + fields[0];
            return true;
        }

        long parsedEpoch = 0;
        if (!parseStrictNonNegativeLong(fields[3], parsedEpoch)) {
            outCode = 502;
            outIncidentType = "INVALID_EPOCH";
            outDetails = "Line " + std::to_string(expectedId) + ": " + fields[3];
            return true;
        }

        if (fields[5] != "Elves" && fields[5] != "Dwarves") {
            outCode = 504;
            outIncidentType = "SUSPECT_PARTY_CASING";
            outDetails = "Line " + std::to_string(expectedId) + ": " + fields[5];
            return true;
        }

        const std::string lowerName = toLowerStr(fields[4]);
        for (const std::string& existing : seenNamesLower) {
            if (existing == lowerName) {
                outCode = 503;
                outIncidentType = "DUPLICATE_IN_FILE";
                outDetails = fields[4];
                return true;
            }
        }
        seenNamesLower.push_back(lowerName);
    }

    return false;
}

void loadVoteRecordsFile(const std::string& filename, std::vector<User>& users) {
    users.clear();

    errno = 0;
    std::ifstream in(filename);
    if (!in.is_open()) {
        if (errno == ENOENT) {
            return;
        }
        throw MalformedFileException(500, "UNREADABLE_VOTES_FILE", filename);
    }

    std::vector<std::string> lines;
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        lines.push_back(line);
    }

    if (in.bad()) {
        throw MalformedFileException(500, "UNREADABLE_VOTES_FILE", filename);
    }

    int errCode = 0;
    std::string incidentType;
    std::string details;
    if (isMalformedFile(lines, errCode, incidentType, details)) {
        throw MalformedFileException(errCode, incidentType, details);
    }

    for (const std::string& validLine : lines) {
        const std::vector<std::string> fields = splitPipeFields(validLine);
        unsigned int parsedId = 0;
        long parsedEpoch = 0;
        parseStrictUnsignedInt(fields[0], parsedId);
        parseStrictNonNegativeLong(fields[3], parsedEpoch);

        users.emplace_back(parsedId, fields[1], fields[2], parsedEpoch, fields[4], fields[5]);
    }
}

bool logSecurityEvent(const std::string& logFilename,
                      const std::string& incidentType,
                      const std::string& details) {
    unsigned int maxEid = 0;

    errno = 0;
    std::ifstream in(logFilename);
    if (!in.is_open()) {
        if (errno != ENOENT) {
            return false;
        }
    } else {
        std::string line;
        while (std::getline(in, line)) {
            if (line.empty()) {
                continue;
            }
            const std::vector<std::string> fields = splitPipeFields(line);
            unsigned int eid = 0;
            if (!fields.empty() && parseStrictUnsignedInt(fields[0], eid)) {
                if (eid > maxEid) {
                    maxEid = eid;
                }
            }
        }
        if (in.bad()) {
            return false;
        }
        in.close();
    }

    const unsigned int nextEid = maxEid + 1;
    const long epoch = static_cast<long>(std::time(nullptr));
    std::string dateStr;
    std::string timeStr;
    User::formatTimestamp(epoch, dateStr, timeStr);

    const bool needLeadingNewline = logFileNeedsLeadingNewline(logFilename);

    std::ofstream out(logFilename, std::ios::app);
    if (!out.is_open()) {
        return false;
    }

    if (needLeadingNewline) {
        out << '\n';
    }

    out << nextEid << '|'
        << dateStr << '|'
        << timeStr << '|'
        << epoch << '|'
        << incidentType << '|'
        << details << '\n';

    if (out.fail()) {
        return false;
    }

    out.flush();
    if (out.fail()) {
        return false;
    }

    out.close();
    return !out.fail();
}

bool hasVoted(const std::vector<User>& users, const std::string& fullName) {
    const std::string targetLower = toLowerStr(fullName);
    for (const User& user : users) {
        if (toLowerStr(user.getFullName()) == targetLower) {
            return true;
        }
    }
    return false;
}

void declareWinner(const std::vector<User>& users,
                   const std::vector<SystemMessage>& systemMessages) {
    int elvesCount = 0;
    int dwarvesCount = 0;

    for (const User& user : users) {
        if (user.getParty() == "Elves") {
            ++elvesCount;
        } else if (user.getParty() == "Dwarves") {
            ++dwarvesCount;
        }
    }

    std::cout << getSystemMessage(systemMessages, 159)
              << "Elves - " << elvesCount << " votes, "
              << "Dwarves - " << dwarvesCount << " votes\n";

    if (elvesCount > dwarvesCount) {
        std::cout << getSystemMessage(systemMessages, 153)
                  << "Elves - " << elvesCount << " votes\n";
    } else if (dwarvesCount > elvesCount) {
        std::cout << getSystemMessage(systemMessages, 153)
                  << "Dwarves - " << dwarvesCount << " votes\n";
    } else if (users.size() >= 2) {
        std::size_t lastIdx = 0;
        std::size_t secondLastIdx = 1;
        if (isChronologicallyAfter(users[secondLastIdx], users[lastIdx])) {
            lastIdx = 1;
            secondLastIdx = 0;
        }

        for (std::size_t i = 2; i < users.size(); ++i) {
            if (isChronologicallyAfter(users[i], users[lastIdx])) {
                secondLastIdx = lastIdx;
                lastIdx = i;
            } else if (isChronologicallyAfter(users[i], users[secondLastIdx])) {
                secondLastIdx = i;
            }
        }

        std::cout << getSystemMessage(systemMessages, 154)
                  << users[secondLastIdx].getParty() << "\n";
    }
}

void displayAdminFileView(const std::string& votesFilename,
                          const std::string& logFilename,
                          const std::vector<SystemMessage>& systemMessages) {
    std::cout << getSystemMessage(systemMessages, 500) << "\n";

    try {
        std::vector<User> adminUsers;
        loadVoteRecordsFile(votesFilename, adminUsers);
    } catch (const MalformedFileException& e) {
        std::cout << getSystemMessage(systemMessages, e.getCode())
                  << " - " << e.getIncidentType() << ": " << e.what() << "\n";
    }

    printRawFileReadOnly(votesFilename, 500, systemMessages);
    printRawFileReadOnly(logFilename, 506, systemMessages);
}