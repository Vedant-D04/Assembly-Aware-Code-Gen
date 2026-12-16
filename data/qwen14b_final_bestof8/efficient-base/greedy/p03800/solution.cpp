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
    bool possible = true;

    // Try assigning the first animal as a sheep
    result[0] = 'S';
    for(int i = 1; i < N; ++i){
        if(s[i-1] == 'o'){
            if(result[i-1] == 'S') result[i] = 'S';
            else result[i] = 'W';
        }else{
            if(result[i-1] == 'S') result[i] = 'W';
            else result[i] = 'S';
        }
    }

    // Check consistency for the last animal
    if(s[N-1] == 'o'){
        if(result[N-1] != result[0]) possible = false;
    }else{
        if(result[N-1] == result[0]) possible = false;
    }

    if(!possible){
        cout << "-1\n";
        return 0;
    }

    // If the first assignment is not possible, try assigning the first animal as a wolf
    if(possible){
        cout << string(result.begin(), result.end()) << "\n";
        return 0;
    }

    result[0] = 'W';
    for(int i = 1; i < N; ++i){
        if(s[i-1] == 'o'){
            if(result[i-1] == 'W') result[i] = 'W';
            else result[i] = 'S';
        }else{
            if(result[i-1] == 'W') result[i] = 'S';
            else result[i] = 'W';
        }
    }

    // Check consistency for the last animal
    if(s[N-1] == 'o'){
        if(result[N-1] != result[0]) possible = false;
    }else{
        if(result[N-1] == result[0]) possible = false;
    }

    if(!possible){
        cout << "-1\n";
    }else{
        cout << string(result.begin(), result.end()) << "\n";
    }

    return 0;
}
