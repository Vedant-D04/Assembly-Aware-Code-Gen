#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, A, B;
    cin >> N >> A >> B;
    
    vector<int> p(N);
    for (int i = 0; i < N; ++i) {
        cin >> p[i];
    }
    
    if (N == 1) {
        cout << 0 << endl;
        return 0;
    }
    
    long long min_cost = 0;
    
    for (int i = 0; i < N; ++i) {
        if (p[i] != i + 1) {
            int j = i;
            while (p[j] != i + 1) {
                ++j;
            }
            
            if (j - i <= N - j + i) {
                min_cost += (long long)A * (j - i);
            } else {
                min_cost += (long long)B * (N - j + i);
            }
            
            reverse(p.begin() + i, p.begin() + j + 1);
        }
    }
    
    cout << min_cost << endl;
    
    return 0;
}
