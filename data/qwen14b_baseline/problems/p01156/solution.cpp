#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>

using namespace std;

int main() {
    unordered_map<string, vector<string>> defeatMap = {
        {"Rock", {"Fire", "Scissors", "Snake", "Human", "Tree", "Wolf", "Sponge"}},
        {"Fire", {"Scissors", "Snake", "Human", "Tree", "Wolf", "Sponge", "Paper"}},
        {"Scissors", {"Snake", "Human", "Tree", "Wolf", "Sponge", "Paper", "Air"}},
        {"Snake", {"Human", "Tree", "Wolf", "Sponge", "Paper", "Air", "Water"}},
        {"Human", {"Tree", "Wolf", "Sponge", "Paper", "Air", "Water", "Dragon"}},
        {"Tree", {"Wolf", "Sponge", "Paper", "Air", "Water", "Dragon", "Devil"}},
        {"Wolf", {"Sponge", "Paper", "Air", "Water", "Dragon", "Devil", "Lightning"}},
        {"Sponge", {"Paper", "Air", "Water", "Dragon", "Devil", "Lightning", "Gun"}},
        {"Paper", {"Air", "Water", "Dragon", "Devil", "Lightning", "Gun", "Rock"}},
        {"Air", {"Water", "Dragon", "Devil", "Lightning", "Gun", "Rock", "Fire"}},
        {"Water", {"Dragon", "Devil", "Lightning", "Gun", "Rock", "Fire", "Scissors"}},
        {"Dragon", {"Devil", "Lightning", "Gun", "Rock", "Fire", "Scissors", "Snake"}},
        {"Devil", {"Lightning", "Gun", "Rock", "Fire", "Scissors", "Snake", "Human"}},
        {"Lightning", {"Gun", "Rock", "Fire", "Scissors", "Snake", "Human", "Tree"}},
        {"Gun", {"Rock", "Fire", "Scissors", "Snake", "Human", "Tree", "Wolf"}}
    };

    string gestures[15] = {"Rock", "Fire", "Scissors", "Snake", "Human", "Tree", "Wolf", "Sponge", "Paper", "Air", "Water", "Dragon", "Devil", "Lightning", "Gun"};

    int N;
    while (cin >> N) {
        if (N == 0) break;
        vector<int> count(15, 0);
        for (int i = 0; i < N; ++i) {
            string hand;
            cin >> hand;
            for (int j = 0; j < 15; ++j) {
                if (hand == gestures[j]) {
                    count[j]++;
                    break;
                }
            }
        }

        bool hasWinner = false;
        string winner;
        for (int i = 0; i < 15; ++i) {
            if (count[i] > 0) {
                bool canWin = true;
                for (const string& defeated : defeatMap[gestures[i]]) {
                    for (int j = 0; j < 15; ++j) {
                        if (defeated == gestures[j] && count[j] > 0) {
                            canWin = false;
                            break;
                        }
                    }
                    if (!canWin) break;
                }
                if (canWin) {
                    if (hasWinner) {
                        cout << "Draw" << endl;
                        hasWinner = false;
                        break;
                    } else {
                        winner = gestures[i];
                        hasWinner = true;
                    }
                }
            }
        }
        if (hasWinner) {
            cout << winner << endl;
        } else {
            cout << "Draw" << endl;
        }
    }
    return 0;
}
