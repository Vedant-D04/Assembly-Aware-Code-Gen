#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cin >> s;
    int n = s.length();
    int rock = 0, paper = 0;
    int score = 0;

    for(int i = 0; i < n; ++i) {
        if(s[i] == 'g') { // TopCoDeer plays Rock
            if(rock > paper) {
                --rock;
                ++score;
            } else {
                ++paper;
            }
        } else { // TopCoDeer plays Paper
            if(paper >= rock) {
                --paper;
                ++score;
            } else {
                ++rock;
            }
        }
    }

    cout << score << endl;
    return 0;
}
