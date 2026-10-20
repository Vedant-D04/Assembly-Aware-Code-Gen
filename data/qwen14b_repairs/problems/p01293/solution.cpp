#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

struct Card {
    char rank;
    char suit;
};

int getRankValue(char rank) {
    switch (rank) {
        case '2': return 2;
        case '3': return 3;
        case '4': return 4;
        case '5': return 5;
        case '6': return 6;
        case '7': return 7;
        case '8': return 8;
        case '9': return 9;
        case 'T': return 10;
        case 'J': return 11;
        case 'Q': return 12;
        case 'K': return 13;
        case 'A': return 14;
        default: return 0;
    }
}

bool compareCards(const Card& a, const Card& b, char trump) {
    if (a.suit == b.suit) {
        return getRankValue(a.rank) > getRankValue(b.rank);
    }
    if (a.suit == trump) {
        return true;
    }
    return false;
}

char determineWinner(const vector<Card>& trick, char trump) {
    int maxIndex = 0;
    for (int i = 1; i < 4; ++i) {
        if (compareCards(trick[i], trick[maxIndex], trump)) {
            maxIndex = i;
        }
    }
    return "NESW"[maxIndex];
}

int main() {
    string trump;
    while (cin >> trump && trump != "#") {
        vector<vector<Card>> hands(4, vector<Card>(13));
        for (int i = 0; i < 13; ++i) {
            cin >> hands[0][i].rank >> hands[0][i].suit;
        }
        for (int i = 0; i < 13; ++i) {
            cin >> hands[1][i].rank >> hands[1][i].suit;
        }
        for (int i = 0; i < 13; ++i) {
            cin >> hands[2][i].rank >> hands[2][i].suit;
        }
        for (int i = 0; i < 13; ++i) {
            cin >> hands[3][i].rank >> hands[3][i].suit;
        }

        int nsScore = 0, ewScore = 0;
        for (int i = 0; i < 13; ++i) {
            vector<Card> trick = {hands[0][i], hands[1][i], hands[2][i], hands[3][i]};
            char winner = determineWinner(trick, trump[0]);
            if (winner == 'N' || winner == 'S') {
                ++nsScore;
            } else {
                ++ewScore;
            }
        }

        if (nsScore > ewScore) {
            cout << "NS " << nsScore - 6 << endl;
        } else {
            cout << "EW " << ewScore - 6 << endl;
        }
    }
    return 0;
}
