#include <iostream>
using namespace std;

int main() {
    string s;
    cin >> s;
    
    int rock = 0, paper = 0, score = 0;
    
    for(char c : s) {
        if(c == 'g') { // TopCoDeer plays Rock
            if(paper < rock) {
                paper++; // Play Paper to counter Rock
                score++; // Win
            } else {
                rock++; // Play Rock
            }
        } else { // TopCoDeer plays Paper
            if(paper < rock) {
                paper++; // Play Paper
            } else {
                rock++; // Play Rock to counter Paper
                score--; // Lose
            }
        }
    }
    
    cout << score;
}
