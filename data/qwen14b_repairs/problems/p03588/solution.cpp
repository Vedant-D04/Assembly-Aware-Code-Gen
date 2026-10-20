#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<pair<int, int>> facts(N);
    for (int i = 0; i < N; ++i) {
        cin >> facts[i].first >> facts[i].second;
    }
    
    // Sort facts by A_i in descending order
    sort(facts.begin(), facts.end(), [](const pair<int, int>& a, const pair<int, int>& b) {
        return a.first > b.first;
    });
    
    long long max_players = 0;
    long long current_score = 0;
    
    for (const auto& fact : facts) {
        int rank = fact.first;
        int score = fact.second;
        
        // Calculate the minimum number of players required to accommodate this fact
        long long required_players = score - current_score + rank;
        
        if (required_players > max_players) {
            max_players = required_players;
        }
        
        // Update the current score to the highest score seen so far
        current_score = max<long long>(current_score, score);
    }
    
    cout << max_players << endl;
    
    return 0;
}
