#include <iostream>
#include <vector>
#include <cmath>

using namespace std;

vector<int> prime_factors(int n) {
    vector<int> factors;
    for (int i = 2; i <= sqrt(n); ++i) {
        while (n % i == 0) {
            factors.push_back(i);
            n /= i;
        }
    }
    if (n > 1) {
        factors.push_back(n);
    }
    return factors;
}

int main() {
    long long A, B;
    cin >> A >> B;
    
    auto pfA = prime_factors(A);
    auto pfB = prime_factors(B);
    
    sort(pfA.begin(), pfA.end());
    sort(pfB.begin(), pfB.end());
    
    int max_divisors = 0;
    int i = 0, j = 0;
    
    while (i < pfA.size() && j < pfB.size()) {
        if (pfA[i] == pfB[j]) {
            ++max_divisors;
            ++i;
            ++j;
        } else if (pfA[i] < pfB[j]) {
            ++i;
        } else {
            ++j;
        }
    }
    
    cout << max_divisors << endl;
    
    return 0;
}
