<!-- Custom stylesheet -->
<link rel="stylesheet" href="../../_css/main.css">

<!-- Site logo -->
![Site Logo](/_pix/logos/logo-ehw-kb-h32.png)

> [🏚️ README](../../../README.md) | [📁 Courses](../../index.md) | [📚 Vocabulary](../../Vocabulary.md) | [🗓️ Assignments Schedule](../Assignments_Schedule.md) | [🔖 Bookmark](#bookmark)

# 🗳️ Generate a small C++ implementation (v2): Gemini's Reply to my Clarifications (#2)

> --- --- ---
> - **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
> - **Assignment:** Week 16 — Capstone: The Object-Oriented Logic & Architecture Challenge
> - **Program:** FINAL-CAPSTONE: Simple Election Simulator

> - ### **Deliverable:** Prompt Guide, p. 9 #2 — Generate a small C++ implementation

> - **Author:** Eric L. Hepperle
> - **Date Created:** 2026-12-08, 2:26pm
> --- --- ---

> This is one of many **artifacts** based on the assignment steps from page 9 of the [AI Studio Capstone Guide PDF](../../../../01__Getting-Started/CIS_251_AI_Studio_Capstone_Guide.pdf) (aka, "_The Object-Oriented Blueprint & C++ Problem Solver_")

> - Below is Gemini's complete reply with all the code files, compile instructions, requirements-to-function mapping, and acceptance tests. These files are the source for the **[compile milestone](../03__AI-Compile-Milestone/Main.cpp)**.

> - **#CAVEAT:** LONG FILE! _Could take time to load._

## **#GEMINI_REPLY:**

Below is the complete multi-file C++17 implementation built incrementally from your approved blueprint and updated answers (`MAX_FULL_NAME_LENGTH = 61`, configurable `VOTER_BASE_TOTAL`, sequential `ID`s `1..VOTER_BASE_TOTAL`, single internal hyphen rule, strictly read-only `admin` view skipping last-name entry, no-timezone timestamps `g:i:s a`, and strict `SystemMessage` lookup policy).

---

### Step 1: Configuration Constants — `Constants.h`

```cpp
#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <string>

constexpr int MIN_NAME_PART_LENGTH = 2;
constexpr int MAX_FIRST_NAME_LENGTH = 20;
constexpr int MAX_LAST_NAME_LENGTH = 40;
constexpr int MAX_FULL_NAME_LENGTH = 61;
constexpr int VOTER_BASE_TOTAL = 4;
constexpr unsigned int MAX_TRIES = 3;

const std::string VOTES_RECORD_FILENAME = "votes_recorded.txt";
const std::string SECURITY_LOG_FILENAME = "security_log.txt";

#endif
```

---

### Step 2: Messages & Exceptions — `SystemMessage.h` and `SystemMessage.cpp`

#### `SystemMessage.h`
```cpp
#ifndef SYSTEM_MESSAGE_H
#define SYSTEM_MESSAGE_H

#include <stdexcept>
#include <string>
#include <vector>

enum class MessageAudience {
    Voter,
    Admin
};

class SystemMessage {
private:
    int code;
    MessageAudience audience;
    std::string message;

public:
    SystemMessage(int code, MessageAudience audience, const std::string& message);

    int getCode() const;
    MessageAudience getAudience() const;
    const std::string& getMessage() const;
};

class MalformedFileException : public std::runtime_error {
private:
    int code;
    std::string incidentType;

public:
    MalformedFileException(int code,
                           const std::string& incidentType,
                           const std::string& details);

    int getCode() const;
    const std::string& getIncidentType() const;
};

std::vector<SystemMessage> buildSystemMessages();
const std::string& getSystemMessage(const std::vector<SystemMessage>& table, int code);

#endif
```

#### `SystemMessage.cpp`
```cpp
#include "SystemMessage.h"

SystemMessage::SystemMessage(int code, MessageAudience audience, const std::string& message)
    : code(code), audience(audience), message(message) {}

int SystemMessage::getCode() const {
    return code;
}

MessageAudience SystemMessage::getAudience() const {
    return audience;
}

const std::string& SystemMessage::getMessage() const {
    return message;
}

MalformedFileException::MalformedFileException(int code,
                                               const std::string& incidentType,
                                               const std::string& details)
    : std::runtime_error(details), code(code), incidentType(incidentType) {}

int MalformedFileException::getCode() const {
    return code;
}

const std::string& MalformedFileException::getIncidentType() const {
    return incidentType;
}

std::vector<SystemMessage> buildSystemMessages() {
    std::vector<SystemMessage> table;

    // 100-series: prompts, name validation, duplicate notice, ballot entry
    table.emplace_back(100, MessageAudience::Voter,
                       "Welcome to the Elves vs. Dwarves Console Election.");
    table.emplace_back(101, MessageAudience::Voter,
                       "Enter first name (or 'admin'): ");
    table.emplace_back(102, MessageAudience::Voter,
                       "Enter last name: ");
    table.emplace_back(103, MessageAudience::Voter,
                       "Invalid name. Use letters A-Z and at most one internal hyphen (first: 2-20, last: 2-40, full: max 61).");
    table.emplace_back(104, MessageAudience::Voter,
                       "Maximum name attempts reached. Exiting without casting a ballot.");
    table.emplace_back(105, MessageAudience::Voter,
                       "Our records show you have already voted. Duplicate voting is not permitted.");
    table.emplace_back(106, MessageAudience::Voter,
                       "Cast your ballot (A for Elves, B for Dwarves): ");
    table.emplace_back(107, MessageAudience::Voter,
                       "Invalid ballot choice. Please enter A or B.");

    // 150-series: ballot outcome, closure, winner, voter-facing errors
    table.emplace_back(150, MessageAudience::Voter,
                       "Maximum ballot attempts reached. Exiting without recording a vote.");
    table.emplace_back(151, MessageAudience::Voter,
                       "Your vote has been recorded for: ");
    table.emplace_back(152, MessageAudience::Voter,
                       "Election closed.");
    table.emplace_back(153, MessageAudience::Voter,
                       "Winner: ");
    table.emplace_back(154, MessageAudience::Voter,
                       "Tie-breaker winner (second-to-last voter): ");
    table.emplace_back(155, MessageAudience::Voter,
                       "A storage error prevented processing the election records. Please contact an administrator.");
    table.emplace_back(156, MessageAudience::Voter,
                       "Unable to save your vote due to a file write failure. Exiting.");
    table.emplace_back(157, MessageAudience::Voter,
                       "Unable to update the security log. Exiting.");
    table.emplace_back(158, MessageAudience::Voter,
                       "Input stream ended unexpectedly. Exiting.");
    table.emplace_back(159, MessageAudience::Voter,
                       "Final tally: ");

    // 500-series: admin read-only view and integrity diagnostics
    table.emplace_back(500, MessageAudience::Admin,
                       "Admin Diagnostic [500]: Read-only file view / unreadable votes file.");
    table.emplace_back(501, MessageAudience::Admin,
                       "Malformed File [501]: Blank line or wrong field count (expected 6 pipe-delimited fields).");
    table.emplace_back(502, MessageAudience::Admin,
                       "Malformed File [502]: Empty field, invalid/out-of-sequence ID, or non-numeric epoch.");
    table.emplace_back(503, MessageAudience::Admin,
                       "Malformed File [503]: Duplicate voter name detected in file.");
    table.emplace_back(504, MessageAudience::Admin,
                       "Malformed File [504]: Suspect party casing or unknown party value.");
    table.emplace_back(505, MessageAudience::Admin,
                       "Malformed File [505]: Voter base overflow exceeded configured limit.");
    table.emplace_back(506, MessageAudience::Admin,
                       "Admin Diagnostic [506]: Security log is unreadable or could not be written.");

    return table;
}

const std::string& getSystemMessage(const std::vector<SystemMessage>& table, int code) {
    for (const SystemMessage& entry : table) {
        if (entry.getCode() == code) {
            return entry.getMessage();
        }
    }
    throw std::out_of_range("Unknown SystemMessage code requested.");
}
```

---

### Step 3: Voter Entity & Persistence — `User.h` and `User.cpp`

#### `User.h`
```cpp
#ifndef USER_H
#define USER_H

#include <string>

class User {
private:
    unsigned int id;
    std::string fullName;
    std::string party;
    bool alreadyVoted;
    long voteEpoch;
    std::string dateVotedStr;
    std::string timeVotedStr;

public:
    User();
    explicit User(const std::string& fullName);
    User(unsigned int id,
         const std::string& dateVotedStr,
         const std::string& timeVotedStr,
         long voteEpoch,
         const std::string& fullName,
         const std::string& party);

    unsigned int getId() const;
    const std::string& getFullName() const;
    const std::string& getParty() const;
    bool hasAlreadyVoted() const;
    long getVoteEpoch() const;
    const std::string& getDateVotedStr() const;
    const std::string& getTimeVotedStr() const;

    bool castVote(char choice);
    bool recordVote(const std::string& filename, unsigned int nextId);

    static void formatTimestamp(long epoch, std::string& outDate, std::string& outTime);
};

#endif
```

#### `User.cpp`
```cpp
#include "User.h"

#include <ctime>
#include <fstream>
#include <iomanip>
#include <sstream>

namespace {
bool fileNeedsLeadingNewline(const std::string& filename) {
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
}  // namespace

User::User()
    : id(0),
      fullName(""),
      party(""),
      alreadyVoted(false),
      voteEpoch(0),
      dateVotedStr(""),
      timeVotedStr("") {}

User::User(const std::string& fullName)
    : id(0),
      fullName(fullName),
      party(""),
      alreadyVoted(false),
      voteEpoch(0),
      dateVotedStr(""),
      timeVotedStr("") {}

User::User(unsigned int id,
           const std::string& dateVotedStr,
           const std::string& timeVotedStr,
           long voteEpoch,
           const std::string& fullName,
           const std::string& party)
    : id(id),
      fullName(fullName),
      party(party),
      alreadyVoted(true),
      voteEpoch(voteEpoch),
      dateVotedStr(dateVotedStr),
      timeVotedStr(timeVotedStr) {}

unsigned int User::getId() const {
    return id;
}

const std::string& User::getFullName() const {
    return fullName;
}

const std::string& User::getParty() const {
    return party;
}

bool User::hasAlreadyVoted() const {
    return alreadyVoted;
}

long User::getVoteEpoch() const {
    return voteEpoch;
}

const std::string& User::getDateVotedStr() const {
    return dateVotedStr;
}

const std::string& User::getTimeVotedStr() const {
    return timeVotedStr;
}

bool User::castVote(char choice) {
    if (alreadyVoted) {
        return false;
    }

    if (choice == 'A' || choice == 'a') {
        party = "Elves";
    } else if (choice == 'B' || choice == 'b') {
        party = "Dwarves";
    } else {
        return false;
    }

    alreadyVoted = true;
    voteEpoch = static_cast<long>(std::time(nullptr));
    formatTimestamp(voteEpoch, dateVotedStr, timeVotedStr);
    return true;
}

bool User::recordVote(const std::string& filename, unsigned int nextId) {
    if (!alreadyVoted || nextId == 0) {
        return false;
    }

    const bool needLeadingNewline = fileNeedsLeadingNewline(filename);

    std::ofstream out(filename, std::ios::app);
    if (!out.is_open()) {
        return false;
    }

    if (needLeadingNewline) {
        out << '\n';
    }

    out << nextId << '|'
        << dateVotedStr << '|'
        << timeVotedStr << '|'
        << voteEpoch << '|'
        << fullName << '|'
        << party << '\n';

    if (out.fail()) {
        return false;
    }

    out.flush();
    if (out.fail()) {
        return false;
    }

    out.close();
    if (out.fail()) {
        return false;
    }

    id = nextId;
    return true;
}

void User::formatTimestamp(long epoch, std::string& outDate, std::string& outTime) {
    static const char* const MONTHS[12] = {
        "January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"
    };

    std::time_t rawTime = static_cast<std::time_t>(epoch);
    std::tm* localTm = std::localtime(&rawTime);
    if (localTm == nullptr) {
        outDate = "January 1, 1970";
        outTime = "12:00:00 am";
        return;
    }

    const int monthIdx = (localTm->tm_mon >= 0 && localTm->tm_mon < 12) ? localTm->tm_mon : 0;
    const int day = localTm->tm_mday;
    const int year = localTm->tm_year + 1900;

    std::ostringstream dateStream;
    dateStream << MONTHS[monthIdx] << ' ' << day << ", " << year;
    outDate = dateStream.str();

    const int hour24 = localTm->tm_hour;
    const bool isPm = (hour24 >= 12);
    int hour12 = hour24 % 12;
    if (hour12 == 0) {
        hour12 = 12;
    }

    std::ostringstream timeStream;
    timeStream << hour12 << ':'
               << std::setw(2) << std::setfill('0') << localTm->tm_min << ':'
               << std::setw(2) << std::setfill('0') << localTm->tm_sec << ' '
               << (isPm ? "pm" : "am");
    outTime = timeStream.str();
}
```

---

### Step 4: Validation, File I/O, Security Logging & Tally — `ElectionUtils.h` and `ElectionUtils.cpp`

#### `ElectionUtils.h`
```cpp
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
```

#### `ElectionUtils.cpp`
```cpp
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
```

---

### Step 5: Program Entry & Control Flow — `main.cpp`

```cpp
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
```

---

### Build Command (Windows 11 / VS Code / MinGW `g++`)

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp SystemMessage.cpp User.cpp ElectionUtils.cpp -o election.exe
```

---

### Requirement-to-Function Mapping

| Requirement / Rule | Implementing Unit(s) |
|---|---|
| Centralized `100–107`, `150–159`, `500–506` message lookup | `SystemMessage`, `buildSystemMessages()`, `getSystemMessage()` |
| Rule 1: Trimmed names, `A–Z`/`a–z`/single internal `-`, part & `61`-char full limits, separate `MAX_TRIES` (`3`) | `trim()`, `isValidNamePart()`, `isValidFullName()`, `main()` |
| Rule 2: Case-insensitive duplicate check & `DUPLICATE_VOTE_ATTEMPT` logging | `hasVoted()`, `logSecurityEvent()`, `main()` |
| Rule 3: Trimmed `A`/`a` or `B`/`b` ballot input, `MAX_TRIES` (`3`) | `trim()`, `User::castVote()`, `main()` |
| Rule 4: Newline-safe, `flush()`/`close()`-verified write, `WRITE_FAILURE` on fail | `User::recordVote()`, `logSecurityEvent()`, `main()` |
| Rule 5: Clean close at `VOTER_BASE_TOTAL`; `505` / `VOTER_BASE_OVERFLOW` above cap | `isMalformedFile()`, `loadVoteRecordsFile()`, `main()` |
| Rule 6: Majority tally or second-to-last `(voteEpoch, id)` tie-break (`users.size() >= 2`) | `declareWinner()` |
| Admin: Any case of `admin` skips last name, strictly read-only file & `500`-series view | `displayAdminFileView()`, `main()` |
| Timestamp formatting (`F j, Y` and `g:i:s a`, no timezone) | `User::formatTimestamp()` |

---

### Proposed Acceptance Tests (Unrun — Ready to Execute Locally)

These tests have **not** been compiled or executed in this environment; they are proposed for local verification after building `election.exe`:

| # | Scenario | Input / Setup | Expected Result |
|---|---|---|---|
| 1 | Valid vote, first run | Delete `votes_recorded.txt` & `security_log.txt`; input `Jane`, `Doe`, `A` | Prints `151` + `Elves`. `votes_recorded.txt` has `1\|date\|time\|epoch\|Jane Doe\|Elves`. No `security_log.txt` created. |
| 2 | Name validation & single internal hyphen | `J4ne`, then `Valerie`, then `Russell-Clausell`, then `A` | First attempt prints `103`. `Valerie Russell-Clausell` accepted (`-Jane`, `Ann--Marie`, `Jane-` rejected). |
| 3 | Name retries exhausted | `1`, `2`, `3` at first-name prompt | Prints `103` three times, then `104`, exits with no ballot and no file write. |
| 4 | Duplicate voter | `jane`, `DOE` after `Jane Doe` is in `votes_recorded.txt` | `DUPLICATE_VOTE_ATTEMPT` appended to `security_log.txt`; prints `105`; exits with no ballot. |
| 5 | Ballot trim and case | Valid name, then `  b  ` | Accepted as `Dwarves`; prints `151` + `Dwarves`. |
| 6 | Ballot retries exhausted | Valid name, then `x`, `1`, `""` | Prints `107` three times, then `150`; exits with no record written. |
| 7 | Write failure | Set `votes_recorded.txt` read-only (`attrib +R votes_recorded.txt`); vote as new user | `WRITE_FAILURE` appended to `security_log.txt`; prints `156`; `votes_recorded.txt` unchanged. |
| 8 | Clean close at `VOTER_BASE_TOTAL` | File contains `VOTER_BASE_TOTAL` valid sequential records (`1..VOTER_BASE_TOTAL`); run program with any valid name | Prints `152` + `159` + `153`/`154`; exits with no new ballot and no security log entry. |
| 9 | Tie-break (`voteEpoch` then `id`) | `VOTER_BASE_TOTAL` records tied (`Elves` == `Dwarves`), final two epochs distinct; repeat with equal epochs | Distinct epochs: selects earlier of final two by `voteEpoch`. Equal epochs: selects smaller `ID` of final two. |
| 10 | Overflow, ID gap, suspect party | (a) `VOTER_BASE_TOTAL + 1` records (`505`); (b) ID gap `1, 3` (`502`); (c) party `elves` (`504`) | Voter run logs incident (`VOTER_BASE_OVERFLOW`, `INVALID_ID`, `SUSPECT_PARTY_CASING`) and prints `155`. |
| 11 | Admin read-only view | Enter `ADMIN` at first-name prompt (with valid, malformed, or overflow `votes_recorded.txt`) | Skips last-name prompt, prints `500`-series diagnostic + raw contents of both files, makes **no** writes to `security_log.txt`. |