#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string S;
    long long l, r;
    cin >> S >> l >> r;

    int n = S.size();
    string T = S + S;
    int period = n;

    // Find the smallest period of the string T
    for (int i = 1; i <= n; ++i) {
        if (T.substr(0, n - i) == T.substr(i)) {
            period = i;
            break;
        }
    }

    // Calculate the effective range in the periodic string
    long long start = (l - 1) % period;
    long long end = (r - 1) % period;

    // Count the occurrences of each character in the effective range
    vector<int> count(26, 0);
    for (long long i = start; i <= end; ++i) {
        count[T[i] - 'a']++;
    }

    // If the range spans across the boundary of the period, add the counts from the beginning
    if (start > end) {
        for (long long i = 0; i <= end; ++i) {
            count[T[i] - 'a']++;
        }
    }

    // Output the counts
    for (int i = 0; i < 26; ++i) {
        cout << count[i];
        if (i < 25) cout << " ";
    }
    cout << endl;

    return 0;
}
