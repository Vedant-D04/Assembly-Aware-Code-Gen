#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cin >> s;
    int n = s.size();
    
    int max_score = 0;
    int current_score = 0;
    int paper_count = 0;
    int rock_count = 0;
    
    for(int i = 0; i < n; ++i){
        char topco_deer_move = s[i];
        
        if(topco_deer_move == 'p'){
            // TopCoDeer plays Paper
            if(rock_count > paper_count){
                // AtCoDeer plays Rock
                current_score++;
                rock_count--;
            } else {
                // AtCoDeer plays Paper
                paper_count++;
            }
        } else {
            // TopCoDeer plays Rock
            if(paper_count > 0){
                // AtCoDeer plays Paper
                current_score++;
                paper_count--;
            } else {
                // AtCoDeer plays Rock
                rock_count++;
            }
        }
        
        max_score = max(max_score, current_score);
    }
    
    cout << max_score;
}
