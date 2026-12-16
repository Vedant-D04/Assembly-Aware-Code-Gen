#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cin >> s;
    int n = s.size();
    
    int rock = 0, paper = 0;
    int score = 0;
    
    for(int i = 0; i < n; ++i) {
        if(s[i] == 'g') {
            // TopCoDeer plays Rock
            if(paper > 0) {
                --paper;
                ++score; // AtCoDeer plays Paper and wins
            } else {
                ++rock; // AtCoDeer plays Rock and ties
            }
        } else {
            // TopCoDeer plays Paper
            ++paper; // AtCoDeer plays Rock and ties
        }
    }
    
    cout << score << endl;
    return 0;
}
