```cpp
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
using namespace std;

const int REGISTERED_VOTERS_TTL = 4;

class User
{
private:
    string fullName;
    string party;
    bool votedAlready = false;

public:
    User(const string& name) : fullName(name) {}

    string getFullName() const
    {
        return fullName;
    }

    void castVote(const string& selectedParty)
    {
        party = selectedParty;
        votedAlready = true;
    }
};

string isValidName(const string& name)
{
    // TODO: implement the three-word/250-character rules.
    return "";
}

bool loadVoters(vector<User>& voters)
{
    // TODO: read already_voted.txt.
    return true;
}

bool hasVoted(const vector<User>& voters, const string& name)
{
    // TODO: search case-insensitively.
    return false;
}

bool recordVote(User& voter)
{
    // TODO: append one line to already_voted.txt.
    return true;
}

int getVotesForParty(const vector<User>& voters, const string& party)
{
    // TODO: count matching votes.
    return 0;
}

void declareWinner(const vector<User>& voters)
{
    // TODO: calculate winner and write election_results.txt.
}

void reportResults()
{
    // TODO: read election_results.txt and display it.
}

int main()
{
    cout << "Election Simulator Skeleton\n";

    vector<User> voters;
    loadVoters(voters);

    string name;
    cout << "Enter full name: ";
    getline(cin, name);

    if (!isValidName(name).empty())
    {
        cout << "Invalid name\n";
        return 0;
    }

    User voter(name);

    if (hasVoted(voters, name))
    {
        cout << "Sorry, but our records show you have already voted\n";
        return 0;
    }

    char choice;
    cout << "Choose A or B: ";
    cin >> choice;

    if (choice == 'A' || choice == 'a')
        voter.castVote("Elf");
    else
        voter.castVote("Dwarf");

    cout << "Skeleton accepted " << voter.getFullName()
         << "'s ballot.\n";

    return 0;
}
```