#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, X;
    cin >> N >> X;
    
    vector<int> m(N);
    for(int i = 0; i < N; i++) {
        cin >> m[i];
    }
    
    sort(m.begin(), m.end());
    
    int total = 0;
    for(int i = 0; i < N; i++) {
        total += m[i];
    }
    
    if(total > X) {
        cout << -1 << endl;
        return 0;
    }
    
    int remaining = X - total;
    int maxDoughnuts = N;
    
    for(int i = 0; i < N; i++) {
        int additional = remaining / m[0];
        maxDoughnuts += additional;
        remaining -= additional * m[0];
    }
    
    cout << maxDoughnuts << endl;
    
    return 0;
}
