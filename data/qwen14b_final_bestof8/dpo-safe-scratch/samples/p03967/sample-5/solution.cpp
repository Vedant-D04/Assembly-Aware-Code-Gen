#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cin >> s;
    int n = s.size();
    
    int rock = 0, paper = 0;
    int score = 0;
    
    for (char c : s) {
        if (c == 'g') { // TopCoDeer plays Rock
            if (paper > 0) {
                paper--;
                score++;
            } else {
                rock++;
            }
        } else { // TopCoDeer plays Paper
            if (rock > 0) {
                rock--;
                score--;
            } else {
                paper++;
            }
        }
    }
    
    cout << score << endl;
    return 0;
}
