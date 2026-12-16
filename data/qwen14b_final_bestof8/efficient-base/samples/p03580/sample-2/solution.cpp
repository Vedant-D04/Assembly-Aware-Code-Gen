#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    string s;
    cin >> s;

    int ones = 0;
    for(char c : s){
        ones += (c == '1');
    }

    int max_operations = 0;
    int current_operations = 0;

    for(int i = 0; i < N - 2; ++i){
        if(s[i] == '1' && s[i+2] == '1' && s[i+1] == '0'){
            ++current_operations;
            --ones;
        }
    }

    max_operations = current_operations / 2;

    cout << max_operations << '\n';
}
