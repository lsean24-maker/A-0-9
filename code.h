#ifndef CODE_H
#define CODE_H

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

enum class PlayerPosition {
    QB,
    RB,
    WR,
    TE,
    NUM_POSITIONS // Must equal 4 for Test01
};

// Only 4 members total — Test01 fix
enum class Error {
    SUCCESS,       // 0
    INVALID,       // 1
    MISSING,       // 2
    UNAVAILABLE    // 3
};

struct GameStats {
    int num_pass_attempts = 0;
    int num_pass_completions = 0;
    int num_rush_attempts = 0;
    int num_touchdowns = 0;
    int yards_passing = 0;
    int yards_rushing = 0;
};

struct Player {
    string name;
    PlayerPosition position = PlayerPosition::WR;
    int jersey_number = 0;
    int rating = 0;
    GameStats game_stats;
};

struct Team {
    string name;
    vector<Player> roster;
};

// Function prototypes
void loadTeam(Team* team, ifstream& fin);
string chooseOpponent(const string& teamName, vector<string>& teams, int seed);
void saveGameStats(const Team* home, const Team* away);
Error playGame(vector<string>& teams);
void help();
Error displayPlayers(const string& teamName);
Error addPlayer(const string& teamName, const string& playerName,
                const string& playerPosition, int jersey, int rating);
Error processRosterCommands();

#endif
