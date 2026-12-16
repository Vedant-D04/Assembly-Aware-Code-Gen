#include <iostream>
#include <string>
#include <algorithm>
#include <cctype>

using namespace std;

int char_to_int(char c) {
    if (isdigit(c)) return c - '0';
    else return c - 'A' + 10;
}

long long power(long long base, long long exp, long long mod) {
    long long result = 1;
    while (exp > 0) {
        if (exp & 1) result = (result * base) % mod;
        base = (base * base) % mod;
        exp >>= 1;
    }
    return result;
}

long long modular_inverse(long long a, long long mod) {
    return power(a, mod - 2, mod);
}

long long chinese_remainder_theorem(const vector<long long>& remainders, const vector<long long>& moduli) {
    long long prod = 1, result = 0;
    for (long long mod : moduli) prod *= mod;

    for (size_t i = 0; i < moduli.size(); ++i) {
        long long p = prod / moduli[i];
        result += remainders[i] * modular_inverse(p, moduli[i]) * p;
        result %= prod;
    }
    return result;
}

long long convert_base(const string& num_str, int base) {
    long long num = 0;
    for (char c : num_str) {
        num = num * base + char_to_int(c);
    }
    return num;
}

int count_trailing_zeros(int N, const string& M_str) {
    long long M = convert_base(M_str, N);
    long long trailing_zeros = 0;

    for (int p = 2; ; ++p) {
        long long prime_power = 0;
        for (long long k = p; k <= M; k *= p) {
            prime_power += M / k;
        }
        if (prime_power == 0) break;
        trailing_zeros = min(trailing_zeros, prime_power);
    }

    return trailing_zeros;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string N_str, M_str;
    while (true) {
        cin >> N_str >> M_str;
        if (N_str == "0" && M_str == "0") break;
        int N = stoi(N_str);
        cout << count_trailing_zeros(N, M_str) << "\n";
    }

    return 0;
}
