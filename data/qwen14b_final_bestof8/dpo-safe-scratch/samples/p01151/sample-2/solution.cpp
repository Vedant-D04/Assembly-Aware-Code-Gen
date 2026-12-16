#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canPlay(int card, const vector<int>& played) {
    int sum = 0;
    for (int c : played) {
        sum += c;
    }
    return sum % card == 0;
}

bool solve(vector<int>& cards, vector<int>& played, vector<int>& result) {
    if (played.size() == cards.size()) {
        return true;
    }

    sort(cards.begin(), cards.end());

    for (int i = 0; i < cards.size(); ++i) {
        if (canPlay(cards[i], played)) {
            played.push_back(cards[i]);
            result.push_back(cards[i]);
            cards.erase(cards.begin() + i);

            if (solve(cards, played, result)) {
                return true;
            }

            cards.insert(cards.begin() + i, played.back());
            result.pop_back();
            played.pop_back();
        }
    }

    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);

    int N;
    while (cin >> N && N != 0) {
        vector<int> cards(N);
        for (int i = 0; i < N; ++i) {
            cin >> cards[i];
        }

        vector<int> played;
        vector<int> result;

        if (solve(cards, played, result)) {
            for (int i = 0; i < result.size(); ++i) {
                cout << result[i];
                if (i < result.size() - 1) {
                    cout << " ";
                }
            }
            cout << "\n";
        } else {
            cout << "No\n";
        }
    }

    return 0;
}
