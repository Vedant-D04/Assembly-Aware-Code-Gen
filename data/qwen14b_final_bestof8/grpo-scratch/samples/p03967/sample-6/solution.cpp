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
                --rock;
                ++score; // AtCoDeer plays Paper and wins
            } else {
                ++paper; // AtCoDeer plays Rock
            }
        } else { // TopCoDeer plays Paper
            if (paper < rock) {
                --rock;
                --score; // AtCoDeer plays Rock and loses
            } else {
                ++paper; // AtCoDeer plays Paper
            }
        }
    }
    
    cout << score << endl;
    return 0;
}
