#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cin >> s;
    
    int n = s.size();
    int rockCount = 0;
    int paperCount = 0;
    int score = 0;
    
    for (char c : s) {
        if (c == 'g') { // TopCoDeer plays Rock
            if (rockCount > paperCount) {
                // AtCoDeer plays Paper and wins
                paperCount++;
                score++;
            } else {
                // AtCoDeer plays Rock and ties
                rockCount++;
            }
        } else { // TopCoDeer plays Paper
            if (paperCount < rockCount) {
                // AtCoDeer plays Rock and wins
                rockCount++;
                score++;
            } else {
                // AtCoDeer plays Paper and ties
                paperCount++;
            }
        }
    }
    
    cout << score << endl;
    return 0;
}
