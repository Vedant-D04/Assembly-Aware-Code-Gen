#include <iostream>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    string s;
    cin >> s;

    int ans = 0;
    for (int i = 1; i < N - 1; ++i) {
        if (s[i-1] == '1' && s[i] == '0' && s[i+1] == '1') {
            ++ans;
            s[i-1] = '0';
            s[i+1] = '0';
        }
    }

    cout << ans << '\n';
    return 0;
}
