#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canPlay(const vector<int>& cards, int i, const vector<bool>& used, int sum) {
    return !used[i] && (sum % cards[i] == 0);
}

bool backtrack(vector<int>& cards, vector<int>& result, vector<bool>& used, int sum, int pos) {
    if (pos == cards.size()) {
        return true;
    }
    for (int i = 0; i < cards.size(); ++i) {
        if (canPlay(cards, i, used, sum)) {
            used[i] = true;
            result.push_back(cards[i]);
            if (backtrack(cards, result, used, sum + cards[i], pos + 1)) {
                return true;
            }
            result.pop_back();
            used[i] = false;
        }
    }
    return false;
}

int main() {
    int N;
    while (cin >> N) {
        if (N == 0) break;
        vector<int> cards(N);
        for (int i = 0; i < N; ++i) {
            cin >> cards[i];
        }
        sort(cards.begin(), cards.end());
        vector<bool> used(N, false);
        vector<int> result;
        if (backtrack(cards, result, used, 0, 0)) {
            for (int i = 0; i < result.size(); ++i) {
                cout << result[i];
                if (i < result.size() - 1) cout << " ";
            }
            cout << endl;
        } else {
            cout << "No" << endl;
        }
    }
    return 0;
}
