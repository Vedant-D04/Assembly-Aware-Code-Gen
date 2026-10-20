#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

int main() {
    string line;
    while (getline(cin, line)) {
        if (line == "0") break;
        
        int n = stoi(line);
        getline(cin, line);
        
        vector<char> votes(n);
        for (int i = 0; i < n; ++i) {
            votes[i] = line[i];
        }
        
        unordered_map<char, int> count;
        char winner = ' ';
        int votes_needed = 0;
        bool tie = false;
        
        for (int i = 0; i < n; ++i) {
            count[votes[i]]++;
            
            // Determine the current leader
            char current_winner = ' ';
            int max_count = 0;
            for (const auto& [candidate, cnt] : count) {
                if (cnt > max_count) {
                    max_count = cnt;
                    current_winner = candidate;
                }
            }
            
            // Check if the current leader is ensured to win
            int remaining_votes = n - i - 1;
            bool can_win = true;
            for (const auto& [candidate, cnt] : count) {
                if (candidate != current_winner && cnt + remaining_votes >= max_count) {
                    can_win = false;
                    break;
                }
            }
            
            if (can_win) {
                winner = current_winner;
                votes_needed = i + 1;
                break;
            }
        }
        
        if (winner == ' ') {
            cout << "TIE" << endl;
        } else {
            cout << winner << " " << votes_needed << endl;
        }
    }
    
    return 0;
}
