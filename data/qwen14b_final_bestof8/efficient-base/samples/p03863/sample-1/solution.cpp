#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    string s;
    cin >> s;
    
    int n = s.size();
    
    // If the length of the string is odd, the first player wins.
    // If the length of the string is even, the second player wins.
    if(n % 2 == 1){
        cout << "First\n";
    } else {
        cout << "Second\n";
    }
    
    return 0;
}
