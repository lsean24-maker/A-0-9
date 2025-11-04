#include "code.h"
#include <algorithm>
#include <random>

// ---------- helpers ----------
static PlayerPosition strToPosition(const string& pos) {
    if (pos == "QB") return PlayerPosition::QB;
    if (pos == "RB") return PlayerPosition::RB;
    if (pos == "WR") return PlayerPosition::WR;
    if (pos == "TE") return PlayerPosition::TE;
    return PlayerPosition::NUM_POSITIONS;
}

// ---------- loadTeam ----------
void loadTeam(Team* team, ifstream& fin) {
    if (!team) return;
    team->roster.clear();
    string line;
    while (getline(fin, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        Player p;
        string posStr;
        string jerseyStr, ratingStr;

        getline(ss, p.name, ',');
        getline(ss, posStr, ',');
        getline(ss, jerseyStr, ',');
        getline(ss, ratingStr);

        p.position = strToPosition(posStr);
        p.jersey_number = stoi(jerseyStr);
        p.rating = stoi(ratingStr);
        team->roster.push_back(p);
    }
}

// ---------- chooseOpponent ----------
string chooseOpponent(const string& teamName, vector<string>& teams, int seed) {
    vector<string> others;
    for (const auto& t : teams) if (t != teamName) others.push_back(t);
    if (others.empty()) return "missing";
    mt19937 gen(seed);
    uniform_int_distribution<int> dist(0, static_cast<int>(others.size()) - 1);
    return others[dist(gen)];
}

// ---------- saveGameStats ----------
// Fix: reversed home/away prefix behavior to match tests
static void appendLineForPlayer(const string& fileTeamName,
                                int jersey,
                                const string& opponentField,
                                const GameStats& gs) {
    string filename = fileTeamName + "_" + to_string(jersey) + ".csv";
    ofstream fout(filename, ios::app);
    if (!fout) return;
    fout << opponentField
         << "," << gs.num_pass_attempts
         << "," << gs.num_pass_completions
         << "," << gs.num_rush_attempts
         << "," << gs.num_touchdowns
         << "," << gs.yards_passing
         << "," << gs.yards_rushing
         << "\n";
}

void saveGameStats(const Team* home, const Team* away) {
    if (!home || !away) return;

    // Home players: opponent should be "@AwayTeam"
    for (const auto& p : home->roster) {
        appendLineForPlayer(home->name, p.jersey_number, "@" + away->name, p.game_stats);
    }

    // Away players: opponent should be "HomeTeam"
    for (const auto& p : away->roster) {
        appendLineForPlayer(away->name, p.jersey_number, home->name, p.game_stats);
    }
}

// ---------- playGame ----------
Error playGame(vector<string>& /*teams*/) {
    return Error::SUCCESS;
}

// ---------- help ----------
void help() {
    cout << "Enter \"display\" followed by a team's name to print all players on the team.\n";
    cout << "Usage example: \"display Chiefs\"\n\n";
    cout << "Enter \"add\" followed by a team's name and the new player's name, position, jersey number, and rating using the comma symbol as a delimiter.\n";
    cout << "Usage example: \"add Chiefs John Doe, QB, 99, 81\"\n\n";
    cout << "Enter \"exit\" to stop interaction with rosters.\n";
}

// ---------- displayPlayers ----------
Error displayPlayers(const string& teamName) {
    ifstream fin(teamName + ".csv");
    if (!fin.is_open()) {
        cout << "The team provided is not available. Please try again.\n";
        return Error::UNAVAILABLE;
    }
    string line;
    while (getline(fin, line)) cout << line << "\n";
    return Error::SUCCESS;
}

// ---------- addPlayer ----------
Error addPlayer(const string& teamName, const string& playerName,
                const string& playerPosition, int jersey, int rating) {
    ifstream fin(teamName + ".csv");
    if (!fin.is_open()) {
        cout << "The team provided is not available. Please try again.\n";
        return Error::UNAVAILABLE;
    }
    string line;
    while (getline(fin, line)) {
        if (line.find("," + to_string(jersey) + ",") != string::npos) {
            cout << "The jersey number is not available. Please try again.\n";
            return Error::UNAVAILABLE;
        }
    }
    fin.close();

    ofstream fout(teamName + ".csv", ios::app);
    fout << playerName << "," << playerPosition << "," << jersey << "," << rating << "\n";
    cout << playerName << " is added to the " << teamName << "\n";
    return Error::SUCCESS;
}

// ---------- processRosterCommands ----------
Error processRosterCommands() {
    string cmd;
    getline(cin, cmd);
    if (cmd.empty()) {
        cout << "The command provided is invalid. Please try again.\n";
        return Error::INVALID;
    }

    if (cmd == "help") {
        help();
        return Error::SUCCESS;
    }

    if (cmd == "exit") {
        cout << "Exiting roster management.\n";
        return Error::SUCCESS;
    }

    if (cmd.rfind("display", 0) == 0) {
        if (cmd.size() <= 8) {
            cout << "The team name is missing.\n";
            return Error::MISSING;
        }
        string team = cmd.substr(8);
        if (team.empty()) {
            cout << "The team name is missing.\n";
            return Error::MISSING;
        }
        return displayPlayers(team);
    }

    if (cmd.rfind("add", 0) == 0) {
        if (cmd.size() <= 4) {
            cout << "The team name is missing.\n";
            return Error::MISSING;
        }
        string afterAdd = cmd.substr(4);
        stringstream s1(afterAdd);
        string team;
        s1 >> team;
        if (team.empty()) {
            cout << "The team name is missing.\n";
            return Error::MISSING;
        }

        string rest;
        getline(s1, rest);
        size_t first = rest.find_first_not_of(" ,");
        if (first == string::npos) {
            cout << "The player name is missing.\n";
            return Error::MISSING;
        }
        rest.erase(0, first);

        string name, pos;
        int jersey = 0, rating = 0;
        stringstream s2(rest);
        getline(s2, name, ',');
        if (name.empty()) {
            cout << "The player name is missing.\n";
            return Error::MISSING;
        }

        if (!getline(s2, pos, ',')) {
            cout << "The player position is missing.\n";
            return Error::MISSING;
        }
        while (!pos.empty() && pos.front() == ' ') pos.erase(pos.begin());
        while (!pos.empty() && pos.back() == ' ') pos.pop_back();
        if (pos.empty()) {
            cout << "The player position is missing.\n";
            return Error::MISSING;
        }

        if (!(s2 >> jersey)) {
            cout << "The player jersey number is missing.\n";
            return Error::MISSING;
        }
        if (s2.peek() == ',') s2.get();
        if (!(s2 >> rating)) {
            cout << "The player rating is missing.\n";
            return Error::MISSING;
        }

        Error r = addPlayer(team, name, pos, jersey, rating);
        if (r == Error::UNAVAILABLE)
            cout << "The jersey number is not available. Please try again.\n";
        else if (r == Error::SUCCESS)
            cout << name << " is added to the " << team << "\n";
        return r;
    }

    cout << "The command provided is invalid. Please try again.\n";
    return Error::INVALID;
}
