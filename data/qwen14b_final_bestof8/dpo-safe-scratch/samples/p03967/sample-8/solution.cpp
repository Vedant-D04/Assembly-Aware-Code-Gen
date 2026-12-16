#include <iostream>
#include <string>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    string s;
    cin >> s;
    int n = s.size();
    int rock = 0, paper = 0;
    int score = 0;
    for(int i = 0; i < n; ++i){
        if(s[i] == 'g'){
            if(rock > paper){
                ++score;
                --rock;
            }
            else{
                ++paper;
            }
        }
        else{
            if(paper > rock){
                ++score;
                --paper;
            }
            else{
                ++rock;
            }
        }
    }
    cout << score << '\n';
}
