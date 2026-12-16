#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    string s;
    cin >> s;
    int n = s.size();
    int rock = 0, paper = 0, score = 0;
    for(int i = 0; i < n; ++i){
        if(s[i] == 'g'){
            if(paper > 0){
                --paper;
                ++score;
            } else {
                ++rock;
            }
        } else {
            if(rock > paper){
                --rock;
                ++score;
            }
            ++paper;
        }
    }
    cout << score << '\n';
    return 0;
}
