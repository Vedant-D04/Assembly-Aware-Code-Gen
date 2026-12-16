#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cin >> s;
    int n = s.size();
    int max_score = 0;
    int rock_count = 0, paper_count = 0;

    for (char c : s) {
        if (c == 'g') {
            if (rock_count > paper_count) {
                max_score++;
                paper_count++;
            } else {
                rock_count++;
            }
        } else {
            if (paper_count < rock_count) {
                max_score++;
                rock_count++;
            } else {
                paper_count++;
            }
        }
    }

    cout << max_score << endl;
    return 0;
}
