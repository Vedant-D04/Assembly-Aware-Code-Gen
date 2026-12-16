#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canPlay(int card, const vector<int>& played) {
    int sum = 0;
    for (int p : played) {
        sum += p;
    }
    return sum % card == 0;
}

bool solve(vector<int>& cards, vector<int>& played) {
    if (played.size() == cards.size()) {
        return true;
    }

    for (size_t i = 0; i < cards.size(); ++i) {
        if (cards[i] != -1 && (played.empty() || canPlay(cards[i], played))) {
            int temp = cards[i];
            cards[i] = -1;
            played.push_back(temp);

            if (solve(cards, played)) {
                return true;
            }

            played.pop_back();
            cards[i] = temp;
        }
    }

    return false;
}

void printSolution(const vector<int>& cards) {
    for (int card : cards) {
        cout << card << " ";
    }
    cout << endl;
}

int main() {
    int N;
    while (cin >> N) {
        if (N == 0) {
            break;
        }
        vector<int> cards(N);
        for (int& card : cards) {
            cin >> card;
        }

        vector<int> played;
        if (solve(cards, played)) {
            printSolution(played);
        } else {
            cout << "No" << endl;
        }
    }
    return 0;
}
