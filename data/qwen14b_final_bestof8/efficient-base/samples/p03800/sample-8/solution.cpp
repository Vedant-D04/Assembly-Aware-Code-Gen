#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    string s;
    cin >> s;

    vector<char> result(N, ' ');
    result[0] = 'S'; // Assume the first animal is a sheep

    for(int i = 1; i < N; ++i){
        if(s[i-1] == 'o'){
            if(result[i-1] == 'S') result[i] = 'S';
            else result[i] = 'W';
        }
        else{
            if(result[i-1] == 'S') result[i] = 'W';
            else result[i] = 'S';
        }
    }

    // Check consistency for the last animal
    if(s[N-1] == 'o'){
        if((result[0] == 'S' && result[N-1] == 'S') || (result[0] == 'W' && result[N-1] == 'W')){
            // Consistent
        }
        else{
            cout << "-1\n";
            return 0;
        }
    }
    else{
        if((result[0] == 'S' && result[N-1] == 'W') || (result[0] == 'W' && result[N-1] == 'S')){
            // Consistent
        }
        else{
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
