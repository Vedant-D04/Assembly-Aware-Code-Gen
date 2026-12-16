#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int N, K;
    cin >> N >> K;

    vector<long long> A(N);
    for (int i = 0; i < N; ++i) {
        cin >> A[i];
    }

    long long sum = 0;
    unordered_map<int, int> mod_count;
    mod_count[0] = 1; // Base case for subsequence starting from index 0
    int result = 0;

    for (int i = 0; i < N; ++i) {
        sum += A[i];
        int current_mod = (sum % K + K) % K;
        
        // Calculate the required mod to find valid subsequences ending at i
        int required_mod = (current_mod - (i + 1) + K) % K;
        
        // Check if there are any previous prefix sums with the required mod
        if (mod_count.find(required_mod) != mod_count.end()) {
            result += mod_count[required_mod];
        }
        
        // Update the count of the current prefix sum modulo K
        mod_count[current_mod]++;
    }

    cout << result << endl;
    return 0;
}
