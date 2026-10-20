#include <iostream>
#include <vector>
#include <numeric>
#include <algorithm>

using namespace std;

int main() {
    long long N, M;
    cin >> N >> M;
    
    vector<long long> L(M);
    for(long long &li : L) {
        cin >> li;
    }
    
    // Calculate the greatest common divisor (GCD) of all Li
    long long gcd_all = L[0];
    for(long long i = 1; i < M; ++i) {
        gcd_all = gcd(gcd_all, L[i]);
    }
    
    // Check if the GCD of all Li is 1
    if(gcd_all == 1) {
        cout << "Yes";
    } else {
        cout << "No";
    }
    
    return 0;
}
