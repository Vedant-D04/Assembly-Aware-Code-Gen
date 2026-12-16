#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cin >> s;
    
    int n = s.size();
    int rockCount = 0;
    int paperCount = 0;
    int maxScore = 0;
    
    for (char c : s) {
        if (c == 'g') {
            // TopCoDeer plays Rock
            if (rockCount > paperCount) {
                // AtCoDeer plays Paper
                paperCount++;
                maxScore++;
            } else {
                // AtCoDeer plays Rock
                rockCount++;
            }
        } else {
            // TopCoDeer plays Paper
            if (rockCount > paperCount) {
                // AtCoDeer plays Rock
                rockCount++;
                maxScore++;
            } else {
                // AtCoDeer plays Paper
                paperCount++;
            }
        }
    }
    
    cout << maxScore << endl;
    return 0;
}
