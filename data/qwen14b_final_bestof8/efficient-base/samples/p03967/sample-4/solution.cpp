#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    cin >> s;
    int n = s.size();
    int rock = 0, paper = 0;
    int score = 0;

    for(int i = 0; i < n; ++i){
        if(s[i] == 'g'){ // TopCoDeer plays Rock
            if(paper > rock){
                // Play Rock to counter the excess Paper
                ++rock;
                ++score;
            } else {
                // Play Paper to maintain the balance
                ++paper;
            }
        } else { // TopCoDeer plays Paper
            if(rock > paper){
                // Play Paper to counter the excess Rock
                ++paper;
                ++score;
            } else {
                // Play Rock to maintain the balance
                ++rock;
            }
        }
    }

    cout << score << '\n';
    return 0;
}
