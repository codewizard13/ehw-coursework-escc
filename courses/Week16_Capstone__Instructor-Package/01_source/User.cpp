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