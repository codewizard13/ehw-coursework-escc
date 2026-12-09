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