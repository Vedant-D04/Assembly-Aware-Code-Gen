#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    ll N, R;
    cin >> N >> R;

    // Compute the adjustment factor directly
    ll adjustment = max(0LL, 100 * (10 - N));
    
    // Calculate the Inner Rating
    ll inner_rating = R + adjustment;
    
    cout << inner_rating << '\n';
}
