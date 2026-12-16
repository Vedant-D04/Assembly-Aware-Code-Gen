#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cin >> s;
    int n = s.size();
    
    int rock = 0, paper = 0;
    int score = 0;
    
    for (int i = 0; i < n; ++i) {
        if (s[i] == 'g') { // TopCoDeer plays Rock
            if (rock > paper) {
                // AtCoDeer plays Paper
                paper++;
                score++;
            } else {
                // AtCoDeer plays Rock
                rock++;
            }
        } else { // TopCoDeer plays Paper
            if (paper < rock) {
                // AtCoDeer plays Rock
                rock++;
                score++;
            } else {
                // AtCoDeer plays Paper
                paper++;
            }
        }
    }
    
    cout << score << endl;
    return 0;
}
