#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cin >> s;
    
    int g = 0, p = 0;
    int wins = 0, losses = 0;
    
    for(int i = 0; i < s.size(); ++i) {
        if(s[i] == 'g') {
            if(p < g) {
                ++p;
                ++wins;
            } else {
                ++g;
            }
        } else if(s[i] == 'p') {
            if(p < g) {
                ++p;
            } else {
                ++g;
                ++losses;
            }
        }
    }
    
    cout << wins - losses;
}
