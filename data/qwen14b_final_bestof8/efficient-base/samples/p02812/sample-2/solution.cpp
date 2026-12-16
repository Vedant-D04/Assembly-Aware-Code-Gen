#include <iostream>
#include <cstdio>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N;
    cin >> N;
    char S[N];
    cin >> S;

    int count = 0;
    for (int i = 0; i <= N - 3; ++i) {
        if (S[i] == 'A' && S[i + 1] == 'B' && S[i + 2] == 'C') {
            ++count;
        }
    }

    cout << count << '\n';

    return 0;
}
