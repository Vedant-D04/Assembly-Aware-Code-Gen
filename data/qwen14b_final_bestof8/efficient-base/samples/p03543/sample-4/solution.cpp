#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;

    int a = N / 1000;
    int b = (N / 100) % 10;
    int c = (N / 10) % 10;
    int d = N % 10;

    if((a == b && b == c) || (b == c && c == d)){
        cout << "Yes\n";
    } else {
        cout << "No\n";
    }

    return 0;
}
