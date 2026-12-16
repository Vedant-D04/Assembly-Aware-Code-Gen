#include <iostream>
#include <string>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string S;
    cin >> S;

    int n = S.size();
    int maxLength = 0;

    for (int i = 0; i < n; ++i) {
        int currentLength = 0;
        for (int j = i; j < n; ++j) {
            if (S[j] == 'A' || S[j] == 'C' || S[j] == 'G' || S[j] == 'T') {
                ++currentLength;
                if (currentLength > maxLength) {
                    maxLength = currentLength;
                }
            } else {
                break;
            }
        }
    }

    cout << maxLength << '\n';
    return 0;
}
