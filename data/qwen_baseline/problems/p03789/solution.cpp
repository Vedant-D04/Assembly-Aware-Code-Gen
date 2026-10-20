#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    string n;
    cin >> n;
    int ans = 0;
    for (char c : n) {
        ans += c - '0';
    }
    cout << ans << endl;
    return 0;
}
