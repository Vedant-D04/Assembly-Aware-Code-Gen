#include <bits/stdc++.h>
using namespace std;

int main() {
    string S;
    cin >> S;

    int hug = 0;
    int ssize = S.size();

    // Use two pointers to compare characters from the start and end
    for (int i = 0, j = ssize - 1; i < j; ++i, --j) {
        if (S[i] != S[j]) {
            ++hug;
        }
    }

    cout << hug << '\n';

    return 0;
}
