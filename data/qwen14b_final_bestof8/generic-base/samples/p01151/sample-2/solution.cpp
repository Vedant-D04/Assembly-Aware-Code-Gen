#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canPlay(int sum, int card) {
    return sum % card == 0;
}

bool solve(vector<int>& cards, vector<int>& result, vector<bool>& used, int sum, int pos) {
    if (pos == cards.size()) {
        return true;
    }
    for (int i = 0; i < cards.size(); ++i) {
        if (!used[i] && canPlay(sum + cards[i], cards[i])) {
            used[i] = true;
            result[pos] = cards[i];
            if (solve(cards, result, used, sum + cards[i], pos + 1)) {
                return true;
            }
            used[i] = false;
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N;
    while (cin >> N && N != 0) {
        vector<int> cards(N);
        for (int i = 0; i < N; ++i) {
            cin >> cards[i];
        }
        sort(cards.begin(), cards.end());
        
        vector<int> result(N);
        vector<bool> used(N, false);
        
        if (solve(cards, result, used, 0, 0)) {
            for (int i = 0; i < N; ++i) {
                cout << result[i] << (i == N - 1 ? '\n' : ' ');
            }
        } else {
            cout << "No\n";
        }
    }
    return 0;
}
