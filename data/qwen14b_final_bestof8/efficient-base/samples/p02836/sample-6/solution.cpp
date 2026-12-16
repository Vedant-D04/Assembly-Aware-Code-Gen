#include <iostream>
#include <string>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    string S;
    cin >> S;
    
    int n = S.length();
    int hugs = 0;
    
    for(int i = 0; i < n / 2; ++i){
        if(S[i] != S[n - i - 1]){
            ++hugs;
        }
    }
    
    cout << hugs << '\n';
    return 0;
}
