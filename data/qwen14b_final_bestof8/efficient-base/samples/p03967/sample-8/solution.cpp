#include <iostream>
#include <string>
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
            if(paper > 0){
                --paper;
                ++score;
            } else {
                ++rock;
            }
        } else { // TopCoDeer plays Paper
            ++paper;
            if(rock > 0){
                --rock;
                ++score;
            }
        }
    }

    cout << score << '\n';
    return 0;
}
