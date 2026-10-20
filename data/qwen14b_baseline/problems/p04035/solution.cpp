#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, L;
    cin >> N >> L;
    
    vector<long long> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }
    
    vector<int> result;
    long long current_length = 0;
    
    for (int i = 0; i < N - 1; ++i) {
        current_length += a[i];
        if (current_length >= L) {
            result.push_back(i + 1);
            current_length = a[i + 1];
        } else {
            cout << "Impossible" << endl;
            return 0;
        }
    }
    
    if (current_length + a[N - 1] < L) {
        cout << "Impossible" << endl;
        return 0;
    }
    
    cout << "Possible" << endl;
    for (int i : result) {
        cout << i << endl;
    }
    
    return 0;
}
