#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

bool canPlay(vector<int>& hand, vector<int>& played) {
    int sum = 0;
    for (int card : played) {
        sum += card;
    }
    for (int card : hand) {
        if (sum % card == 0) {
            return true;
        }
    }
    return false;
}

bool solve(vector<int>& hand, vector<int>& played, vector<int>& result) {
    if (hand.empty()) {
        return true;
    }
    
    for (size_t i = 0; i < hand.size(); ++i) {
        int card = hand[i];
        vector<int> newHand = hand;
        newHand.erase(newHand.begin() + i);
        
        if (played.empty() || canPlay(newHand, played)) {
            played.push_back(card);
            result.push_back(card);
            
            if (solve(newHand, played, result)) {
                return true;
            }
            
            played.pop_back();
            result.pop_back();
        }
    }
    return false;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    int N;
    while (cin >> N && N != 0) {
        vector<int> hand(N);
        for (int i = 0; i < N; ++i) {
            cin >> hand[i];
        }
        
        vector<int> played;
        vector<int> result;
        
        if (solve(hand, played, result)) {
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
