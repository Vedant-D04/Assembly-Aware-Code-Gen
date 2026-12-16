#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool solve(vector<int>& cards, vector<int>& result, int index, int sum) {
    if (index == cards.size()) {
        return true;
    }
    
    for (int i = 0; i < cards.size(); ++i) {
        if (cards[i] != -1 && (sum == 0 || sum % cards[i] == 0)) {
            int temp = cards[i];
            cards[i] = -1;
            result[index] = temp;
            if (solve(cards, result, index + 1, sum + temp)) {
                return true;
            }
            cards[i] = temp;
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    while (true) {
        int N;
        cin >> N;
        if (N == 0) {
            break;
        }
        
        vector<int> cards(N);
        for (int i = 0; i < N; ++i) {
            cin >> cards[i];
        }
        
        vector<int> result(N);
        if (solve(cards, result, 0, 0)) {
            for (int i = 0; i < N; ++i) {
                cout << result[i] << (i == N - 1 ? "\n" : " ");
            }
        } else {
            cout << "No\n";
        }
    }
    
    return 0;
}
