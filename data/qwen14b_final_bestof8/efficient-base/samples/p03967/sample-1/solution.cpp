#include <iostream>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    int n = s.size();
    int rock = 0, paper = 0;
    int score = 0;

    for (char c : s) {
        if (c == 'g') { // TopCoDeer plays Rock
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

    cout << score << '\n';
    return 0;
}
