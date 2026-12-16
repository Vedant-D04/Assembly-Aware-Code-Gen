#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1000000007;

int main() {
    int n, k;
    cin >> n >> k;
    vector<int> a(n);
    for (int i = 0; i < n; ++i) {
        cin >> a[i];
    }

    // Sort the array to facilitate pattern matching
    sort(a.begin(), a.end());

    // Calculate the prefix XORs
    vector<int> prefix_xor(n + 1, 0);
    for (int i = 1; i <= n; ++i) {
        prefix_xor[i] = prefix_xor[i - 1] ^ a[i - 1];
    }

    // Count the number of valid sequences
    long long ans = 0;
    for (int i = 0; i < n; ++i) {
        int target = prefix_xor[n] ^ prefix_xor[i];
        if (target == k) {
            ans += 1;
        }
    }

    // Print the result modulo MOD
    cout << ans % MOD << endl;

    return 0;
}
