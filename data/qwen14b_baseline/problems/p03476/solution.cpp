#include <iostream>
#include <vector>
using namespace std;

const int MAX = 100000;
vector<bool> is_prime(MAX + 1, true);

void sieve() {
    is_prime[0] = is_prime[1] = false;
    for (int i = 2; i * i <= MAX; ++i) {
        if (is_prime[i]) {
            for (int j = i * i; j <= MAX; j += i) {
                is_prime[j] = false;
            }
        }
    }
}

int count_similar(int l, int r) {
    int count = 0;
    for (int i = l; i <= r; i += 2) {
        if (is_prime[i] && is_prime[(i + 1) / 2]) {
            ++count;
        }
    }
    return count;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(0);
    
    sieve();
    
    int Q;
    cin >> Q;
    while (Q--) {
        int l, r;
        cin >> l >> r;
        cout << count_similar(l, r) << '\n';
    }
    
    return 0;
}
