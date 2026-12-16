#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canPlay(const vector<int>& cards, int index, vector<bool>& played) {
    int sum = 0;
    for (int i = 0; i < played.size(); ++i) {
        if (played[i]) {
            sum += cards[i];
        }
    }
    return sum % cards[index] == 0;
}

bool solve(vector<int>& cards, vector<bool>& played, vector<int>& result, int depth) {
    if (depth == cards.size()) {
        return true;
    }
    
    for (int i = 0; i < cards.size(); ++i) {
        if (!played[i] && (depth == 0 || canPlay(cards, i, played))) {
            played[i] = true;
            result.push_back(cards[i]);
            
            if (solve(cards, played, result, depth + 1)) {
                return true;
            }
            
            result.pop_back();
            played[i] = false;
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
        
        vector<bool> played(N, false);
        vector<int> result;
        
        if (solve(cards, played, result, 0)) {
            for (int card : result) {
                cout << card << " ";
            }
            cout << "\n";
        } else {
            cout << "No\n";
        }
    }
    
    return 0;
}
