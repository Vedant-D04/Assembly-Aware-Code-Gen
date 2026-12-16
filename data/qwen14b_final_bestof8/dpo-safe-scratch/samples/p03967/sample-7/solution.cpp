#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cin >> s;
    int n = s.length();
    
    // Variables to keep track of the counts of Rock and Paper used by AtCoDeer
    int rockCount = 0;
    int paperCount = 0;
    
    // Variable to store AtCoDeer's score
    int score = 0;
    
    for(int i = 0; i < n; ++i) {
        if(s[i] == 'g') { // TopCoDeer plays Rock
            if(rockCount > paperCount) {
                // AtCoDeer can play Paper and win
                ++paperCount;
                ++score;
            } else {
                // AtCoDeer plays Rock to follow the condition
                ++rockCount;
            }
        } else { // TopCoDeer plays Paper
            if(paperCount < rockCount) {
                // AtCoDeer can play Rock and win
                ++rockCount;
                ++score;
            } else {
                // AtCoDeer plays Paper to follow the condition
                ++paperCount;
            }
        }
    }
    
    cout << score << endl;
    return 0;
}
