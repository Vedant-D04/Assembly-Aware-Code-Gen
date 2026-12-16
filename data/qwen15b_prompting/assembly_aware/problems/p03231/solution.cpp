#include <iostream>
#include <string>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    string S, T;
    cin >> S >> T;

    // Check if the lengths of S and T are divisible by N and M respectively
    if (N % M != 0 || M % N != 0) {
        cout << -1 << endl;
        return 0;
    }

    // Calculate the length of the common prefix and suffix
    int commonPrefixLength = 0;
    int commonSuffixLength = 0;
    while (commonPrefixLength < N && commonSuffixLength < M && S[commonPrefixLength] == T[commonSuffixLength]) {
        commonPrefixLength++;
        commonSuffixLength++;
    }

    // Calculate the length of the good string
    int goodStringLength = N + M - 2 * commonPrefixLength;

    // Print the result
    cout << goodStringLength << endl;

    return 0;
}
