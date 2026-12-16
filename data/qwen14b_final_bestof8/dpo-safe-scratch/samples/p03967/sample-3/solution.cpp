#include <bits/stdc++.h>
using namespace std;

int main(){
    string s;
    cin >> s;
    int n = s.size();
    vector<int> prefix_rock(n+1);
    vector<int> prefix_paper(n+1);
    
    // Calculate prefix sums for Rock and Paper
    for(int i = 1; i <= n; ++i){
        prefix_rock[i] = prefix_rock[i-1];
        prefix_paper[i] = prefix_paper[i-1];
        if(s[i-1] == 'g') ++prefix_rock[i];
        else ++prefix_paper[i];
    }
    
    int max_score = INT_MIN;
    // Try to find the optimal strategy
    for(int i = 1; i <= n; ++i){
        int rock_count = prefix_rock[i];
        int paper_count = prefix_paper[n] - prefix_paper[i];
        
        int wins = 0;
        int losses = 0;
        
        if(rock_count >= paper_count){
            wins += rock_count - paper_count;
            losses += paper_count;
        }else{
            losses += rock_count;
            wins += paper_count - rock_count;
        }
        
        int ties = n - (wins + losses);
        int score = wins - losses;
        max_score = max(max_score, score);
    }
    
    cout << max_score << "\n";
}
