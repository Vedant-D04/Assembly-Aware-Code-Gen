#include <iostream>
#include <vector>
#include <string>
#include <sstream>

using namespace std;

int cardValue(char card) {
    if (card == 'A') return 11;
    if (card == 'T' || card == 'J' || card == 'Q' || card == 'K') return 10;
    return card - '0';
}

int main() {
    int N;
    cin >> N;
    cin.ignore(); // Consume newline after N

    while (N--) {
        string initialHand;
        getline(cin, initialHand);
        string deck;
        getline(cin, deck);

        vector<char> dealerHand;
        stringstream ss(initialHand);
        char card;
        while (ss >> card) {
            dealerHand.push_back(card);
        }

        vector<char> remainingDeck;
        ss.clear();
        ss.str(deck);
        while (ss >> card) {
            remainingDeck.push_back(card);
        }

        int score = 0;
        int aces = 0;

        // Calculate initial score
        for (char card : dealerHand) {
            int value = cardValue(card);
            score += value;
            if (card == 'A') aces++;
        }

        // Dealer's play
        bool hasBlackjack = (score == 21 && dealerHand.size() == 2);
        bool bust = false;

        while (score <= 16 || (score == 17 && aces > 0)) {
            if (remainingDeck.empty()) {
                break;
            }
            char card = remainingDeck.front();
            remainingDeck.erase(remainingDeck.begin());
            int value = cardValue(card);
            score += value;
            if (card == 'A') {
                aces++;
            }
            if (score > 21) {
                if (aces > 0) {
                    score -= 10;
                    aces--;
                } else {
                    bust = true;
                    break;
                }
            }
        }

        if (hasBlackjack) {
            cout << "blackjack" << endl;
        } else if (bust) {
            cout << "bust" << endl;
        } else {
            cout << score << endl;
        }
    }

    return 0;
}
