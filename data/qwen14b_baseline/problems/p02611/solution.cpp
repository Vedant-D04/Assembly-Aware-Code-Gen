#include <iostream>
#include <vector>

using namespace std;

const int MOD = 1e9 + 7;

long long modPow(long long base, long long exp, int mod) {
    long long result = 1;
    base = base % mod;
    while (exp > 0) {
        if (exp % 2 == 1)
            result = (result * base) % mod;
        exp = exp >> 1;
        base = (base * base) % mod;
    }
    return result;
}

int main() {
    int T;
    cin >> T;
    vector<long long> results(T);
    
    for (int t = 0; t < T; ++t) {
        long long N;
        cin >> N;
        
        if (N < 10) {
            results[t] = 0;
            continue;
        }
        
        long long sum = 0;
        for (long long s1 = 0; s1 <= N / 10; ++s1) {
            for (long long s2 = s1 + 1; s2 <= N / 10; ++s2) {
                for (long long n1 = 0; n1 <= N / 10; ++n1) {
                    for (long long n2 = n1 + 1; n2 <= N / 10; ++n2) {
                        for (long long u1 = 0; u1 <= N / 10; ++u1) {
                            for (long long u2 = u1 + 1; u2 <= N / 10; ++u2) {
                                for (long long k1 = 0; k1 <= N / 10; ++k1) {
                                    for (long long k2 = k1 + 1; k2 <= N / 10; ++k2) {
                                        for (long long e1 = 0; e1 <= N / 10; ++e1) {
                                            for (long long e2 = e1 + 1; e2 <= N / 10; ++e2) {
                                                if (s1 + s2 + n1 + n2 + u1 + u2 + k1 + k2 + e1 + e2 <= N) {
                                                    long long product = ((s2 - s1) % MOD * (n2 - n1) % MOD) % MOD;
                                                    product = (product * (u2 - u1) % MOD) % MOD;
                                                    product = (product * (k2 - k1) % MOD) % MOD;
                                                    product = (product * (e2 - e1) % MOD) % MOD;
                                                    sum = (sum + product) % MOD;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        
        results[t] = sum;
    }
    
    for (int t = 0; t < T; ++t) {
        cout << results[t] << "\n";
    }
    
    return 0;
}
