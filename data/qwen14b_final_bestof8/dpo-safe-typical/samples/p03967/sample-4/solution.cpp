#include <iostream>
using namespace std;
#define ll long long

int main() {
    string s;
    cin >> s;

    int wins = 0, losses = 0;
    int rocks = 0, papers = 0;

    for(int i = 0; i < s.size(); i++) {
        if(s[i] == 'g') {
            if(papers < rocks) {
                papers++;
                wins++;
            } else {
                rocks++;
            }
        } else if(s[i] == 'p') {
            if(papers < rocks) {
                papers++;
            } else {
                rocks++;
                losses++;
            }
        }
    }

    cout << wins - losses;
}
