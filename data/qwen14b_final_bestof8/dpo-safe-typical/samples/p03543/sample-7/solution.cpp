#include <bits/stdc++.h>
using namespace std;

int main() {
    string a;
    cin >> a;

    bool isGood = false;
    for(int i = 0; i < 2; ++i) {
        if(a[i] == a[i+1] && a[i+1] == a[i+2]) {
            isGood = true;
            break;
        }
    }

    cout << (isGood ? "Yes" : "No") << '\n';

    return 0;
}
