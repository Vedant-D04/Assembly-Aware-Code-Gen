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
                score++;
                paperCount++;
            } else {
                rockCount++;
            }
        } else { // TopCoDeer plays Paper
            if (paperCount < rockCount) {
                score++;
                rockCount++;
            } else {
                paperCount++;
            }
        }
    }
    
    cout << score << endl;
    return 0;
}
