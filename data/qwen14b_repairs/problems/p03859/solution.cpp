#include <algorithm>
#include <iostream>
#include <vector>
#include <numeric>
using namespace std;

const int MOD = 1000000007;

int main() {
    int N, M;
    cin >> N >> M;
    string S;
    cin >> S;
    
    vector<int> l(M), r(M);
    for (int i = 0; i < M; ++i) {
        cin >> l[i] >> r[i];
        --l[i]; // Convert to 0-based index
        --r[i];
    }
    
    vector<int> segments;
    int start = 0;
    for (int i = 0; i < M; ++i) {
        if (l[i] > start) {
            segments.push_back(start);
            segments.push_back(l[i]);
        }
        start = max(start, r[i] + 1);
    }
    if (start < N) {
        segments.push_back(start);
        segments.push_back(N);
    }
    
    long long result = 1;
    for (size_t i = 0; i < segments.size(); i += 2) {
        int len = segments[i + 1] - segments[i];
        int ones = count(S.begin() + segments[i], S.begin() + segments[i + 1], '1');
        result = result * (len + 1) % MOD;
    }
    
    cout << result << endl;
    return 0;
}
