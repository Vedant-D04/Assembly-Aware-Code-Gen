#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    string s;
    cin >> N >> s;

    vector<char> result(N);

    // Check if we can start with 'S' or 'W'
    bool possible_start_S = true;
    bool possible_start_W = true;

    for(int i = 0; i < N; ++i){
        char left = (i == 0) ? s[N-1] : s[i-1];
        char right = (i == N-1) ? s[0] : s[i+1];

        if(s[i] == 'o'){
            if(left != right){
                if(i == 0){
                    possible_start_S = false;
                }
                else{
                    possible_start_W = false;
                }
            }
        }
        else{
            if(left == right){
                if(i == 0){
                    possible_start_S = false;
                }
                else{
                    possible_start_W = false;
                }
            }
        }
    }

    if(!possible_start_S && !possible_start_W){
        cout << "-1\n";
        return 0;
    }

    if(possible_start_S){
        result[0] = 'S';
    }
    else{
        result[0] = 'W';
    }

    for(int i = 1; i < N; ++i){
        char left = result[i-1];
        char right = (i == N-1) ? result[0] : ' '; // Placeholder, will be filled later

        if(s[i-1] == 'o'){
            if(left == 'S'){
                result[i] = 'S';
            }
            else{
                result[i] = 'W';
            }
        }
        else{
            if(left == 'S'){
                result[i] = 'W';
            }
            else{
                result[i] = 'S';
            }
        }
    }

    // Check consistency for the last element
    if(result[0] == result[N-1]){
        if(s[N-1] == 'x'){
            cout << "-1\n";
            return 0;
        }
    }
    else{
        if(s[N-1] == 'o'){
            cout << "-1\n";
            return 0;
        }
    }

    for(char c : result){
        cout << c;
    }
    cout << '\n';

    return 0;
}
