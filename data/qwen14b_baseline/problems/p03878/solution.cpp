#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

const int MOD = 1e9 + 7;

int main() {
    int N;
    cin >> N;
    
    vector<int> a(N);
    vector<int> b(N);
    
    for(int i = 0; i < N; ++i) {
        cin >> a[i];
    }
    for(int i = 0; i < N; ++i) {
        cin >> b[i];
    }
    
    sort(a.begin(), a.end());
    sort(b.begin(), b.end());
    
    long long min_length = 0;
    for(int i = 0; i < N; ++i) {
        min_length += abs(a[i] - b[i]);
    }
    
    // Calculate the number of permutations of the sockets that give the same minimum length
    long long result = 1;
    for(int i = 1; i <= N; ++i) {
        result = (result * i) % MOD;
    }
    
    cout << result << endl;
    
    return 0;
}
