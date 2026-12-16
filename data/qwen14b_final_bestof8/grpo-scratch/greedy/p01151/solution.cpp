#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canPlay(const vector<int>& cards, int index, vector<bool>& used, int sum) {
    if (index == cards.size()) {
        return true;
    }
    for (int i = 0; i < cards.size(); ++i) {
        if (!used[i] && (sum % cards[i] == 0 || sum == 0)) {
            used[i] = true;
            if (canPlay(cards, index + 1, used, sum + cards[i])) {
                return true;
            }
            used[i] = false;
        }
    }
    return false;
}

void findSolution(const vector<int>& cards) {
    vector<bool> used(cards.size(), false);
    if (canPlay(cards, 0, used, 0)) {
        vector<int> result;
        for (int i = 0; i < cards.size(); ++i) {
            if (used[i]) {
                result.push_back(cards[i]);
            }
        }
        for (int i = 0; i < result.size(); ++i) {
            cout << result[i];
            if (i < result.size() - 1) {
                cout << " ";
            }
        }
        cout << endl;
    } else {
        cout << "No" << endl;
    }
}

int main() {
    int N;
    while (cin >> N && N != 0) {
        vector<int> cards(N);
        for (int i = 0; i < N; ++i) {
            cin >> cards[i];
        }
        findSolution(cards);
    }
    return 0;
}
