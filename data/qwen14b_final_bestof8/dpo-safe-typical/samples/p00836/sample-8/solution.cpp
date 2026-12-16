#include <iostream>
#include <vector>
#include <bitset>

using namespace std;

const int kN = 11000;
bitset<kN + 1> prime;
vector<int> p;

void generatePrimes() {
    prime.set();
    prime[0] = prime[1] = false;
    for (int i = 2; i * i <= kN; ++i) {
        if (prime[i]) {
            for (int j = i * i; j <= kN; j += i) {
                prime[j] = false;
            }
        }
    }
    for (int i = 2; i <= kN; ++i) {
        if (prime[i]) {
            p.push_back(i);
        }
    }
}

int main() {
    generatePrimes();

    int n;
    while (cin >> n, n) {
        int ans = 0;
        int left = 0, right = 0;
        int sum = 0;
        
        while (right <= p.size()) {
            if (sum < n) {
                if (right < p.size()) {
                    sum += p[right++];
                } else {
                    break;
                }
            } else if (sum > n) {
                sum -= p[left++];
            } else {
                ans++;
                sum -= p[left++];
            }
        }
        cout << ans << '\n';
    }
}
