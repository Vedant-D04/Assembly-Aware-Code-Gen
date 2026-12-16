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
        if (c == 'g') {
            if (rock > paper) {
                score++;
                paper++;
            } else {
                rock++;
            }
        } else { // c == 'p'
            if (paper < rock) {
                score++;
                rock--;
            } else {
                paper++;
            }
        }
    }

    cout << score << '\n';
    return 0;
}
