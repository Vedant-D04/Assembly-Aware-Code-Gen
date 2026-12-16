#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool dfs(vector<int>& cards, vector<int>& order, int index, vector<bool>& used, int sum) {
    if (index == cards.size()) {
        return true;
    }
    
    for (int i = 0; i < cards.size(); ++i) {
        if (!used[i] && (sum == 0 || sum % cards[i] == 0)) {
            used[i] = true;
            order[index] = cards[i];
            if (dfs(cards, order, index + 1, used, sum + cards[i])) {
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
        
        vector<int> order(N);
        vector<bool> used(N, false);
        
        if (dfs(cards, order, 0, used, 0)) {
            for (int i = 0; i < N; ++i) {
                cout << order[i];
                if (i < N - 1) {
                    cout << " ";
                }
            }
            cout << "\n";
        } else {
            cout << "No\n";
        }
    }
    
    return 0;
}
