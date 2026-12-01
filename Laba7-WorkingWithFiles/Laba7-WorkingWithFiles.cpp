/*﻿*****************************
* Автор:   Чупин Артем		  *
* Задание: Работа с файлами   *
* Вариант: 31		   	      *
*******************************/

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

vector<string> splitFields(const string& line) {
    vector<string> fields;
    size_t start = 0;
    while (true) {
        size_t separator = line.find(';', start);

        if (separator == string::npos) {
            fields.push_back(line.substr(start));
            break;
        }

        fields.push_back(line.substr(start, separator - start));
        start = separator + 1;
    }
    return fields;
}

bool readInt(const string& text, int& value) {
    istringstream parser(text);
    char extra;

    if (!(parser >> value) || !isfinite(value)) {
        return false;
    }

    return !(parser >> extra);
}

struct sGames {
    string name;
    string type;
    int minPlayers = 0;
    int maxPlayers = 0;
    int duration = 0;
};

int main() {
    string line;
    int gamesCount = 0;
    vector<sGames> gamesList;
    vector<string> fields;
    int playerCount;
    int foundGamesCount = 0;
    int totalDuration = 0;
    double avgDuration = 0.0;
    sGames largestGame;

    ifstream file("Input.txt");

    if (file.is_open() == 0) {
        cout << "Error of open" << endl;
        return 0;
    }
        
    while (getline(file, line)) {
        fields = splitFields(line);

        if (fields.size() != 5) {
            continue;
        }

        sGames game;
        game.name = fields[0];
        game.type = fields[1];

        if (!readInt(fields[2], game.minPlayers) ||
            !readInt(fields[3], game.maxPlayers) ||
            !readInt(fields[4], game.duration)) {
            continue;
        }
        gamesList.push_back(game);
        gamesCount++;
    }

    cout << "Enter count of players: ";
    cin >> playerCount;
    cout << endl;

    for (const sGames& game : gamesList) {
        if (playerCount >= game.minPlayers && playerCount <= game.maxPlayers) {
            cout << game.name << " "
                 << game.minPlayers << "-" << game.maxPlayers << " players "
                 << game.duration << " min" << endl;

            ++foundGamesCount;
            totalDuration += game.duration;
        }
    }

    if (foundGamesCount == 0) {
        cout << "Not found games at " << playerCount << " players" << endl;
    }
    else {
        avgDuration = double(totalDuration) / double(foundGamesCount);
        cout << endl << "AVG duration of games: " << avgDuration << " min" << endl;
    }

    if (!gamesList.empty()) {
        largestGame = gamesList[0];

        for (const sGames& game : gamesList) {
            if (game.maxPlayers > largestGame.maxPlayers) {
                largestGame = game;
            }
        }
        cout << endl << "Game with the highest number of players - "
            << largestGame.name << ": " << largestGame.maxPlayers << endl;
    }

    file.close();

    return 0;
}
