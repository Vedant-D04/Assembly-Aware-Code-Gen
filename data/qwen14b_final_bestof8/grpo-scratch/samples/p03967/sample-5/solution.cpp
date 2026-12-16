#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cin >> s;
    int n = s.size();
    
    int rock_count = 0;
    int paper_count = 0;
    int score = 0;
    
    for (char c : s) {
        if (c == 'g') { // TopCoDeer plays Rock
            if (paper_count > 0) {
                // Use a previously played Paper to win
                paper_count--;
                score++;
            } else {
                // Play Rock to match TopCoDeer's Rock
                rock_count++;
            }
        } else { // TopCoDeer plays Paper
            if (rock_count > 0) {
                // Play Rock to beat TopCoDeer's Paper
                rock_count--;
                score++;
            } else {
                // Play Paper to match TopCoDeer's Paper
                paper_count++;
            }
        }
    }
    
    cout << score << endl;
    return 0;
}
