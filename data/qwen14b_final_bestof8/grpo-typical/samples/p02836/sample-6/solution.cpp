#include <iostream>
#include <string>

using namespace std;

int main() {
    string S;
    cin >> S;

    int hug = 0;
    int ssize = S.size();

    // Use a single loop with a single comparison per iteration
    for (int i = 0; i < ssize / 2; ++i) {
        hug += (S[i] != S[ssize - 1 - i]);
    }

    cout << hug << '\n';
    return 0;
}
