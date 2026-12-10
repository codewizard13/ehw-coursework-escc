# 🗂️ Simple Election Simulator — Instructor Package README

## 📅 Project Information

- **Course:** CIS-251 — C++ Programming | Warren | Fall 2026
- **Project:** Capstone: The Object-Oriented Logic & Architecture Challenge
- **Student Author:** Eric L. Hepperle
- **Implementation source of truth:** [`01_source/`](01_source/)
- **Language/build target:** C++17 console application

---

## 🧭 Purpose and Status

In simple terms, this project is a **small practice election**: voters choose between **Elves** and **Dwarves**, the program saves valid votes, helps prevent the same person from voting twice, and shows the results once enough votes have been collected. It demonstrates how a C++ program can collect information, check it, and keep it for later.

Each run processes **one voter** choosing between Elves and Dwarves. The program validates names and ballots, checks for duplicate voters, appends verified vote records, and reports the tally when the configured voter threshold is reached. It also provides a **read-only admin view** and logs selected file-integrity and voting incidents.

This is a classroom simulation, **not production election or security software**. Its validation and guard clauses are rudimentary **defensive-programming** and **secure-coding practices**: they reject invalid input and malformed saved records, prevent some invalid state transitions, check for duplicate voters, and verify a vote write before counting it. Selected incidents are also logged. These measures support **basic data integrity and accountability**, but are not comprehensive security controls: the `admin` path is unauthenticated, files and logs are plaintext and can be changed outside the program, and the application provides no encryption or cryptographic tamper detection. The second-to-last-voter tie-break is attempted in `ElectionUtils.cpp` but is explicitly marked **nonfunctional** in `Main.cpp`.

See the [full Blueprint Final](00_blueprint/03__Blueprint__Final.md) for all rules and policies, the [one-page blueprint](00_blueprint/04__Blueprint__Final-One-Page.md), and the [sample test data](02_sample-data/01__Sample-Test-Data.md). The package's [source files](01_source/) are the implementation source of truth. Supporting materials also include the [test table](03_tests/Eric-Hepperle-CIS-251-Warren__Assmt16-Capstone-Test-Table.gsheet.pdf), [test evidence](03_tests/Eric-Hepperle-CIS-251-Warren__WK-16-Assmt-Capstone__Test-Evidence.gdoc.pdf), [AI assistance logs](04_AI-Assistance-Logs/), and [design records](05_design-records/).

## 📁 Source Files

| File | Responsibility |
|---|---|
| [`Constants.h`](01_source/Constants.h) | Name limits, retry and closure thresholds, and data filenames. |
| [`User.h`](01_source/User.h) / [`User.cpp`](01_source/User.cpp) | Encapsulated voter record, vote-state invariant, timestamp formatting, and verified vote append. |
| [`SystemMessage.h`](01_source/SystemMessage.h) / [`SystemMessage.cpp`](01_source/SystemMessage.cpp) | `MessageAudience`, `SystemMessage`, `MalformedFileException`, and centralized messages. |
| [`ElectionUtils.h`](01_source/ElectionUtils.h) / [`ElectionUtils.cpp`](01_source/ElectionUtils.cpp) | Input/name helpers, file validation/loading, security logging, duplicate search, winner reporting, and admin view. |
| [`Main.cpp`](01_source/Main.cpp) | One-voter workflow, retry/exit handling, persistence, and election closure. |

The files in `01_source/` are authoritative for this instructor package. Use the current headers for implementation signatures.

## 🛠️ Build and Run

**Compiler verified:** MSYS2 UCRT64 GCC 16.1.0 (`g++.exe (Rev5, Built by MSYS2 project) 16.1.0`). The package sources compiled without warnings using the same source list and flags as the command below; validation used a temporary output name to preserve the packaged executable.

From the instructor-package directory, build the source:

```powershell
Set-Location .\01_source
g++ -std=c++17 -Wall -Wextra -pedantic Main.cpp User.cpp ElectionUtils.cpp SystemMessage.cpp -o election
```

On Windows, the output is `election.exe`. The program reads and writes `votes_recorded.txt` and `security_log.txt` relative to the **current working directory**, not the executable's directory. For a clean first run, create a fresh working directory with no vote file and copy the executable there:

```powershell
New-Item -ItemType Directory -Path .\demo-run | Out-Null
Copy-Item .\election.exe .\demo-run\
Push-Location .\demo-run
.\election.exe
Pop-Location
```

Use a new, unused working-directory name for each clean first run; the commands above expect `demo-run` not to exist yet. A missing vote file is treated as empty and created on the first successful vote. The package's `01_source\votes_recorded.txt` contains four valid sample records, so running from `01_source` starts with an already-closed election. Fictional test scenarios, including malformed-file examples, are documented in [`02_sample-data/01__Sample-Test-Data.md`](02_sample-data/01__Sample-Test-Data.md). Prepare any file-based test in a disposable working directory; do not overwrite the supplied sample data.

## 🔄 Inputs and Outputs

- **Voter path:** Enter first name, last name, then one ballot character: `A`/`a` for Elves or `B`/`b` for Dwarves. Name and ballot input are trimmed for spaces/tabs. Name parts must be 2–20 characters for the first name and 2–40 for the last, contain letters with at most one internal hyphen, and form a full name of no more than 61 characters. Invalid name parts and ballot choices may be retried up to `MAX_TRIES` (`3`).
- **Admin path:** Enter `admin` in any case at the first-name prompt. The program skips the remaining voter prompts, displays diagnostics and raw files read-only, and exits without recording an incident.
- **EOF:** If input ends at a prompt, message `158` is shown and the program exits without a partial vote.
- **Console output:** Prompts, status, errors, closure, and tally messages come from the `SystemMessage` table. Regular voter totals are reported at closure.
- **Persistent output:** Successful votes append to `votes_recorded.txt`; selected duplicate, file-integrity, and write incidents append to `security_log.txt`. Both paths are relative to the working directory.

## ⚖️ Rules and Implementation/Test Mapping

`R1`–`R9` correspond to the complete rules table in the [full blueprint](00_blueprint/03__Blueprint__Final.md). Test IDs refer to the test-table PDF in [`03_tests/`](03_tests/); the package also includes a separate [test-evidence PDF](03_tests/Eric-Hepperle-CIS-251-Warren__WK-16-Assmt-Capstone__Test-Evidence.gdoc.pdf).

| Rule | Implementation | Test-table mapping |
|---|---|---|
| R1: Name trimming, character/length limits, and retries. | `Main.cpp`; `isValidNamePart()`, `isValidFullName()` | T02, T03 |
| R2: Case-insensitive duplicate prevention and incident logging. | `Main.cpp`; `hasVoted()`, `logSecurityEvent()` | T04 |
| R3: Trimmed, single-character A/B ballot and retries. | `Main.cpp`; `User::castVote()` | T05, T06 |
| R4: Count/cache only after verified append; log write failures. | `User::recordVote()`; `Main.cpp` | T01, T07 |
| R5: Close at `VOTER_BASE_TOTAL`; reject overflow. | `Constants.h`; `Main.cpp`; `isMalformedFile()` | T08, T10 |
| R6: Missing/empty file, record validation, and malformed-file errors. | `loadVoteRecordsFile()`; `isMalformedFile()` | T01, T10–T12 |
| R7: Intended tie-break by `(voteEpoch, ID)`; known nonfunctional limitation. | `declareWinner()`; `isChronologicallyAfter()` | T09 failed: Dwarves won, contrary to the expected Elves result. |
| R8: Admin diagnostics and read-only file view. | `Main.cpp`; `displayAdminFileView()` | T13 |
| R9: EOF exits without a partial vote. | `readLine()`; `Main.cpp` | No explicit EOF case is listed in T01–T13; add one and record its observed result. |

### 🧪 Recorded Test Results

**Recorded test results (2026-12-09 00:00:08):** The supplied test-table report marks T01–T08 and T10–T13 as passing (12 of 13); T09 failed. T09 expected Elves to win based on the earlier epoch, but observed Dwarves winning, so the tie-break remains unresolved. The package's [test-table PDF](03_tests/Eric-Hepperle-CIS-251-Warren__Assmt16-Capstone-Test-Table.gsheet.pdf) records expected and actual results with pass/fail status; the [test-evidence PDF](03_tests/Eric-Hepperle-CIS-251-Warren__WK-16-Assmt-Capstone__Test-Evidence.gdoc.pdf) contains supporting evidence. R9 (EOF exits without a partial vote) has no explicit test in T01–T13 and still needs a recorded test. Optional scenarios T14–T16 are not included in the reported results.

## 📚 Data Dictionary

| Name | Type / range | Purpose | Persistent? |
|---|---|---|---|
| `MIN_NAME_PART_LENGTH` | `constexpr unsigned int`, 2 | Minimum trimmed name-part length. | No |
| `MAX_FIRST_NAME_LENGTH`; `MAX_LAST_NAME_LENGTH` | `constexpr unsigned int`, 20; 40 | Maximum first/last-name lengths. | No |
| `MAX_FULL_NAME_LENGTH` | `constexpr unsigned int`, 61 | Maximum joined full name. | No |
| `MAX_TRIES`; `VOTER_BASE_TOTAL` | `constexpr unsigned int`, 3; currently 4 | Input retry limit; configured election-closing total. | No |
| `User::id` | `unsigned int`; `0` before save, then `1` through `VOTER_BASE_TOTAL` (currently 4) | Sequential vote-record ID; assigned after a verified append. | Yes, in vote file |
| `EID` | `unsigned int`; starts at 1 and increases from the largest parseable log ID | Security-log event sequence ID. | Yes, in security log |
| `fullName`; `party` | `std::string`; max 61; `"Elves"` or `"Dwarves"` | Voter identity and choice. | Yes, in vote record |
| `alreadyVoted` | `bool` | Protects the `User` vote-state invariant. | No; reconstructed on file load |
| `voteEpoch` | `long`, nonnegative Unix timestamp after vote | Vote/event time ordering. | Yes, in corresponding file |
| `dateVotedStr`; `timeVotedStr` | `std::string`; `Month d, yyyy`; local `h:mm:ss am/pm` | Human-readable timestamps; no timezone abbreviation. | Yes, in corresponding file |
| `users`; `systemMessages` | `std::vector<User>`; `std::vector<SystemMessage>` | Loaded voter cache; centralized message dictionary. | No |
| `VOTES_RECORD_FILENAME`; `SECURITY_LOG_FILENAME` | `const std::string`; fixed filenames | Persistent vote and incident files. | Filename constants |

## 🏛️ Class Contract and Public API

**`User` invariant:** after a successful `castVote()`, `alreadyVoted` is true, `party` is exactly `"Elves"` or `"Dwarves"`, and `voteEpoch`, `dateVotedStr`, and `timeVotedStr` are set. The historical-record constructor restores this state when loading. `recordVote()` sets the record ID only after the append, flush, and close are verified.

Selected signatures from the package headers (member declarations are shown in their class scope):

```cpp
// User.h
class User {
public:
    User();
    explicit User(const std::string& fullName);
    User(unsigned int id, const std::string& dateVotedStr,
         const std::string& timeVotedStr, long voteEpoch,
         const std::string& fullName, const std::string& party);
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

// SystemMessage.h
enum class MessageAudience { Voter, Admin };
class SystemMessage {
public:
    SystemMessage(int code, MessageAudience audience, const std::string& message);
    int getCode() const;
    MessageAudience getAudience() const;
    const std::string& getMessage() const;
};
class MalformedFileException : public std::runtime_error {
public:
    MalformedFileException(int code, const std::string& incidentType,
                           const std::string& details);
    int getCode() const;
    const std::string& getIncidentType() const;
};
std::vector<SystemMessage> buildSystemMessages();
const std::string& getSystemMessage(const std::vector<SystemMessage>& table, int code);

// ElectionUtils.h
std::string trim(const std::string& text, const std::string& charsToTrim);
std::string toLowerStr(const std::string& text);
bool readLine(const std::string& prompt, std::string& text);
bool isValidNamePart(const std::string& part, int minLen, int maxLen);
bool isValidFullName(const std::string& first, const std::string& last);
bool isMalformedFile(const std::vector<std::string>& lines, int& outCode,
                     std::string& outIncidentType, std::string& outDetails);
void loadVoteRecordsFile(const std::string& filename, std::vector<User>& users);
bool logSecurityEvent(const std::string& logFilename,
                      const std::string& incidentType, const std::string& details);
bool hasVoted(const std::vector<User>& users, const std::string& fullName);
void declareWinner(const std::vector<User>& users,
                   const std::vector<SystemMessage>& systemMessages);
void displayAdminFileView(const std::string& votesFilename,
                          const std::string& logFilename,
                          const std::vector<SystemMessage>& systemMessages);

// Main.cpp
int main();
```

`loadVoteRecordsFile()` fills the caller's vector by reference. `hasVoted()` and `declareWinner()` take const references and do not modify the cached collection. See the [full blueprint's class/function tables](00_blueprint/03__Blueprint__Final.md) for detailed behavior and the source headers for the complete public declarations.

## 📄 File Formats and Failure Policies

**Vote file:** one record per line: `ID|date|time|epoch|name|party`. There are six nonempty fields. IDs are decimal, sequential from 1, and no greater than `VOTER_BASE_TOTAL`; epoch is a nonnegative decimal `long`; party must exactly match `"Elves"` or `"Dwarves"`. Names must be nonempty and unique case-insensitively. Loaded name grammar and full date/time formats are not validated. One trailing `\r` is removed; blank/whitespace-only lines, invalid fields, and overflow are rejected.

**Security log:** `EID|date|time|epoch|type|details`. The next EID is one greater than the largest parseable ID found in the existing log. The current implementation does not sanitize delimiters or newlines in `details`.

- Missing (`ENOENT`) and zero-byte vote files represent an empty first run. Unreadable/malformed files raise `MalformedFileException`; in voter flow, the program tries to log the incident and displays `155`, or `157` if logging fails.
- A failed vote append does not update the cache or count. The program logs `WRITE_FAILURE` and displays `156`, or `157` if logging fails. Appends are newline-safe and verify stream state after write, flush, and close.
- A duplicate voter is logged as `DUPLICATE_VOTE_ATTEMPT` and shown message `105`; if logging fails, message `157` is shown.
- At exactly `VOTER_BASE_TOTAL`, the election closes without an error log. More than the threshold is overflow (`505`).
- The admin view prints diagnostics and raw file contents without changing either file or logging the diagnostic.

## 🔐 API-Key and Privacy Status

This is a local C++ console application. It does not call an external API and requires no API key, password, token, or network credential. The included sample records use fictional data. Keep real voter or other personal information out of submitted files.
## 🔮 Future Updates

These are possible updates I'm considering for developing this project further after grading / class ends.

- [ ] README: Add full error/msg reference table