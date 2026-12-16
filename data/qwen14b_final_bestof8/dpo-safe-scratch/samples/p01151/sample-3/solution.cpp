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

bool backtrack(vector<int>& cards, vector<int>& played, int index) {
    if (index == cards.size()) {
        return true;
    }
    for (int i = 0; i < cards.size(); ++i) {
        if (cards[i] != -1 && (played.empty() || canPlay(cards, played, cards[i]))) {
            int temp = cards[i];
            cards[i] = -1;
            played.push_back(temp);
            if (backtrack(cards, played, index + 1)) {
                return true;
            }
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
        if (backtrack(cards, played, 0)) {
            for (int p : played) {
                cout << p << " ";
            }
            cout << "\n";
        } else {
            cout << "No\n";
        }
    }

    return 0;
}
