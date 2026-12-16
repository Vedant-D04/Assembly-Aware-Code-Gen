#include <bits/stdc++.h>
using namespace std;

int main() {
    string s;
    cin >> s;
    int n = s.size();
    int count = 0;
    for(int i = 0; i < n/2; i++) {
        if(s[i] != s[n-i-1]) {
            count++;
        }
    }
    cout << count << endl;
    return 0;
}
