#include <iostream>
#include <vector>
#include <string>
#include <unordered_map>
#include <algorithm>

using namespace std;

int main() {
    int N, M;
    cin >> N;
    vector<string> blue_cards(N);
    for (int i = 0; i < N; ++i) {
        cin >> blue_cards[i];
    }
    cin >> M;
    vector<string> red_cards(M);
    for (int i = 0; i < M; ++i) {
        cin >> red_cards[i];
    }

    unordered_map<string, int> blue_count;
    unordered_map<string, int> red_count;

    for (const auto& card : blue_cards) {
        ++blue_count[card];
    }
    for (const auto& card : red_cards) {
        ++red_count[card];
    }

    int max_earn = 0;
    for (const auto& [card, count] : blue_count) {
        int earn = count - red_count[card];
        max_earn = max(max_earn, earn);
    }

    cout << max_earn << endl;

    return 0;
}
