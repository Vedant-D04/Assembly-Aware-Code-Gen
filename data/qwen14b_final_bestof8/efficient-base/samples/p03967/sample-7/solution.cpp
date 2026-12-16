#include <iostream>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;

    int n = s.size();
    int max_score = 0;
    int rock_count = 0;
    int paper_count = 0;

    for (char c : s) {
        if (c == 'g') {
            // TopCoDeer plays Rock
            if (rock_count > paper_count) {
                // AtCoDeer plays Paper
                max_score++;
                paper_count++;
            } else {
                // AtCoDeer plays Rock
                rock_count++;
            }
        } else {
            // TopCoDeer plays Paper
            if (paper_count < rock_count) {
                // AtCoDeer plays Rock
                max_score++;
                rock_count++;
            } else {
                // AtCoDeer plays Paper
                paper_count++;
            }
        }
    }

    cout << max_score << '\n';
    return 0;
}
