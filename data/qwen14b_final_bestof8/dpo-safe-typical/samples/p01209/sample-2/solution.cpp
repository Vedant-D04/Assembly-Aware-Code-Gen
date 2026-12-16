#include<iostream>
#include<string>
#include<vector>
#include<cmath>
using namespace std;

typedef long long ll;

ll pow_mod(ll base, ll exp, ll mod) {
    ll result = 1;
    while(exp > 0) {
        if(exp % 2 == 1) {
            result = (result * base) % mod;
        }
        base = (base * base) % mod;
        exp /= 2;
    }
    return result;
}

ll factorial_trailing_zeros(int base, string a) {
    unsigned long long m = 0;
    for(int i=0; i<a.length(); ++i) {
        m *= base;
        if(a[i] <= '9') m += a[i] - '0';
        else m += a[i] - 'A' + 10;
    }

    ll ans = 0;
    for(int i=2; i<=m; ++i) {
        int power = 1;
        ll num = pow_mod(i, power, base);
        while(num == 0 || num % base == 0) {
            ans += (m / i) / power;
            ++power;
            num = pow_mod(i, power, base);
        }
    }
    return ans;
}

int main() {
    int base;
    string a;
    while(cin>>base>>a, base) {
        cout<<factorial_trailing_zeros(base, a)<< '\n';
    }
}
