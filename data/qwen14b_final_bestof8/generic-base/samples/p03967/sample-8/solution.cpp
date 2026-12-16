#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cin >> s;
    int n = s.size();
    int r = 0, p = 0, score = 0;
    for (char c : s) {
        if (c == 'g') {
            if (r > p) {
                ++p;
                ++score;
            } else {
                ++r;
            }
        } else {
            if (p < r) {
                ++p;
            } else {
                ++r;
                --score;
            }
        }
    }
    cout << score << endl;
    return 0;
}
