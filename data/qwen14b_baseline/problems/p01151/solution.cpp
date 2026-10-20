#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canConquer(const vector<int>& cards, const vector<int>& played) {
    int sum = 0;
    for (int card : played) {
        sum += card;
    }
    for (int card : cards) {
        if (sum % card == 0) {
            return true;
        }
    }
    return false;
}

bool solve(vector<int>& cards, vector<int>& played, vector<int>& result) {
    if (played.size() == cards.size()) {
        return true;
    }
    for (size_t i = 0; i < cards.size(); ++i) {
        if (find(played.begin(), played.end(), cards[i]) == played.end()) {
            played.push_back(cards[i]);
            if (canConquer(cards, played)) {
                if (solve(cards, played, result)) {
                    result.push_back(cards[i]);
                    return true;
                }
            }
            played.pop_back();
        }
    }
    return false;
}

int main() {
    int N;
    while (cin >> N && N != 0) {
        vector<int> cards(N);
        for (int i = 0; i < N; ++i) {
            cin >> cards[i];
        }
        vector<int> played;
        vector<int> result;
        if (solve(cards, played, result)) {
            reverse(result.begin(), result.end());
            for (int card : result) {
                cout << card << " ";
            }
            cout << endl;
        } else {
            cout << "No" << endl;
        }
    }
    return 0;
}
