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