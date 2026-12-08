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