#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canPlay(vector<int>& cards, vector<int>& played, int card) {
    int sum = 0;
    for (int p : played) {
        sum += p;
    }
    return sum % card == 0;
}

bool solve(vector<int>& cards, vector<int>& played, vector<int>& result) {
    if (played.size() == cards.size()) {
        return true;
    }
    for (int i = 0; i < cards.size(); ++i) {
        if (cards[i] != -1 && (played.empty() || canPlay(cards, played, cards[i]))) {
            int temp = cards[i];
            cards[i] = -1;
            played.push_back(temp);
            result.push_back(temp);
            if (solve(cards, played, result)) {
                return true;
            }
            result.pop_back();
            played.pop_back();
            cards[i] = temp;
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
