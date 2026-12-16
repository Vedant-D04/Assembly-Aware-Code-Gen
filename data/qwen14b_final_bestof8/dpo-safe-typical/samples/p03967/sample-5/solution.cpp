#include <iostream>
using namespace std;
#define ll long long

int main() {
    string s;
    cin >> s;
    
    int g = 0, p = 0, score = 0;
    
    for(int i = 0; i < s.size(); ++i) {
        if(s[i] == 'g') {
            if(p < g) {
                ++p;
            } else {
                ++g;
                score += 1;
            }
        } else if(s[i] == 'p') {
            if(p < g) {
                ++p;
                score -= 1;
            } else {
                ++g;
            }
        }
    }
    
    cout << score;
    return 0;
}
