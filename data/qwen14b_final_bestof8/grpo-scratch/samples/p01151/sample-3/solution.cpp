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
    if (cards.empty()) {
        return true;
    }
    for (size_t i = 0; i < cards.size(); ++i) {
        if (played.empty() || canPlay(cards, played, cards[i])) {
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
    int N;
    while (cin >> N && N != 0) {
        vector<int> cards(N);
        for (int i = 0; i < N; ++i) {
            cin >> cards[i];
        }
        sort(cards.begin(), cards.end());
        vector<int> played, result;
        if (solve(cards, played, result)) {
            for (int r : result) {
                cout << r << " ";
            }
            cout << endl;
        } else {
            cout << "No" << endl;
        }
    }
    return 0;
}
