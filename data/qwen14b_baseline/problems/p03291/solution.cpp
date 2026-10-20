#include <iostream>
#include <string>
using namespace std;

const int MOD = 1e9 + 7;

int main() {
    string S;
    cin >> S;
    int n = S.size();
    int Q = 0;
    
    // Count the number of '?'
    for (char c : S) {
        if (c == '?') Q++;
    }
    
    // If there are no '?', calculate the ABC number directly
    if (Q == 0) {
        long long ans = 0;
        for (int i = 0; i < n - 2; ++i) {
            if (S[i] == 'A') {
                for (int j = i + 1; j < n - 1; ++j) {
                    if (S[j] == 'B') {
                        for (int k = j + 1; k < n; ++k) {
                            if (S[k] == 'C') {
                                ans++;
                            }
                        }
                    }
                }
            }
        }
        cout << ans % MOD << endl;
        return 0;
    }
    
    // Calculate the number of ways to replace '?' with 'A', 'B', or 'C'
    long long totalStrings = 1;
    for (int i = 0; i < Q; ++i) {
        totalStrings = (totalStrings * 3) % MOD;
    }
    
    // Calculate the contribution of each character position
    long long countA = 0, countB = 0, countC = 0;
    long long ans = 0;
    
    for (int i = 0; i < n; ++i) {
        if (S[i] == 'A' || S[i] == '?') {
            countA++;
        }
        if (S[i] == 'B' || S[i] == '?') {
            countB++;
        }
        if (S[i] == 'C' || S[i] == '?') {
            countC++;
        }
        
        if (i >= 2) {
            if (S[i] == 'C' || S[i] == '?') {
                ans = (ans + (countA * countB) % MOD) % MOD;
            }
        }
    }
    
    // Multiply by the number of ways to replace '?'
    ans = (ans * totalStrings) % MOD;
    
    cout << ans << endl;
    return 0;
}
