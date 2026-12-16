#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    int n = s.size();
    int rock = 0, paper = 0, score = 0;
    
    for (char c : s) {
        if (c == 'g') {
            if (rock > paper) {
                ++paper;
                ++score;
            } else {
                ++rock;
            }
        } else {
            if (paper < rock) {
                ++paper;
            } else {
                ++rock;
                --score;
            }
        }
    }
    
    cout << score << endl;
    return 0;
}
