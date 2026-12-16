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
    
    for (int i = 0; i < n; ++i) {
        if (s[i] == 'p') {
            if (paper < rock) {
                ++paper;
                ++score;
            } else if (rock > 0) {
                --rock;
                ++score;
            }
        } else {
            ++rock;
        }
    }
    
    cout << score << '\n';
    return 0;
}
