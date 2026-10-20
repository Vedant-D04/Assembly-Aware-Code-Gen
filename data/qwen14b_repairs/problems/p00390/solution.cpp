#include <climits>
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N;
    cin >> N;
    
    vector<int> a(N);
    vector<int> w(N);
    
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }
    
    for (int i = 0; i < N; ++i) {
        cin >> w[i];
    }
    
    // Calculate the total frustration for each possible rotation
    int min_frustration = INT_MAX;
    for (int shift = 0; shift < N; ++shift) {
        int current_frustration = 0;
        for (int i = 0; i < N; ++i) {
            int left = (i + N - 1) % N;
            int right = (i + 1) % N;
            if (a[i] == 1 && a[left] == 0) {
                current_frustration += w[i];
            }
            if (a[i] == 0 && a[right] == 1) {
                current_frustration += w[i];
            }
        }
        min_frustration = min(min_frustration, current_frustration);
    }
    
    cout << min_frustration << endl;
    
    return 0;
}
