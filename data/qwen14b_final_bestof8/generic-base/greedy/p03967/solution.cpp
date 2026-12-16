#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cin >> s;
    int n = s.size();
    int rock = 0, paper = 0, score = 0;
    
    for (char c : s) {
        if (c == 'g') {
            if (rock > paper) {
                score++;
                paper++;
            } else {
                rock++;
            }
        } else {
            if (paper < rock) {
                score++;
                rock--;
            } else {
                paper++;
            }
        }
    }
    
    cout << score << endl;
    return 0;
}
