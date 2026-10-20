#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<pair<int, int>> piles(N);
    for (int i = 0; i < N; ++i) {
        cin >> piles[i].first >> piles[i].second;
    }
    
    bool takahashi_wins = false;
    
    for (const auto& [A, K] : piles) {
        if (A % K == 0) {
            takahashi_wins = !takahashi_wins;
        }
    }
    
    if (takahashi_wins) {
        cout << "Takahashi" << endl;
    } else {
        cout << "Aoki" << endl;
    }
    
    return 0;
}
