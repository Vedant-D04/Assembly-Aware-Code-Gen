#include <iostream>
#include <string>
using namespace std;

int main() {
    string S;
    long long K;
    cin >> S >> K;

    int n = S.size();
    int operations = 0;

    // Calculate the number of operations needed for one copy of S
    for (int i = 0; i < n - 1; ++i) {
        if (S[i] == S[i + 1]) {
            operations++;
        }
    }

    // The total number of operations needed for K copies of S
    long long total_operations = (long long)operations * K;

    cout << total_operations << endl;

    return 0;
}
