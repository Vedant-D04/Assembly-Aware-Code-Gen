#include <iostream>
#include <unordered_map>
#include <string>

using namespace std;

typedef signed long long ll;

int main() {
    int N;
    string S;
    cin >> N >> S;

    unordered_map<int, int> L;
    int total_ways = 0;

    for (int mask = 0; mask < (1 << N); ++mask) {
        int hashA = 0, hashB = 0;
        for (int i = 0; i < N; ++i) {
            if (mask & (1 << i)) {
                hashA = (hashA * 26 + S[i] - 'a') % 1000000007;
            } else {
                hashB = (hashB * 26 + S[2 * N - 1 - i] - 'a') % 1000000007;
            }
        }
        L[hashA + hashB * 1000000007]++;
    }

    for (auto& entry : L) {
        total_ways += entry.second * entry.second;
    }

    cout << total_ways << '\n';
    return 0;
}
