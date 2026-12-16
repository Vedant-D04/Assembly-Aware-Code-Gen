#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, X;
    cin >> N >> X;
    
    vector<int> m(N);
    int sum = 0;
    for (int i = 0; i < N; ++i) {
        cin >> m[i];
        sum += m[i];
    }
    
    // Sort the requirements in ascending order
    sort(m.begin(), m.end());
    
    // First, we need to make at least one of each type
    int doughnuts = N;
    X -= sum;
    
    // Now we need to maximize the number of additional doughnuts
    // We can start with the smallest requirement and try to add more doughnuts
    for (int i = 0; i < N; ++i) {
        while (X >= m[i]) {
            X -= m[i];
            ++doughnuts;
        }
    }
    
    cout << doughnuts << endl;
    
    return 0;
}
