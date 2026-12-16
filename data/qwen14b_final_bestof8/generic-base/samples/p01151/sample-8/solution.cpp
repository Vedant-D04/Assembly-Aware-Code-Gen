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

bool solve(vector<int>& cards, vector<int>& played, vector<int>& result) {
    if (played.size() == cards.size()) {
        return true;
    }
    for (size_t i = 0; i < cards.size(); ++i) {
        if (cards[i] != 0 && (played.empty() || canPlay(cards[i], played))) {
            played.push_back(cards[i]);
            result.push_back(cards[i]);
            cards[i] = 0;
            if (solve(cards, played, result)) {
                return true;
            }
            played.pop_back();
            result.pop_back();
            cards[i] = cards[i];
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
        vector<int> played;
        vector<int> result;
        if (solve(cards, played, result)) {
            for (int r : result) {
                cout << r << ' ';
            }
            cout << '\n';
        } else {
            cout << "No\n";
        }
    }
    return 0;
}
