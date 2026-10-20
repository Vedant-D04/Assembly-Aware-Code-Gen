#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int N, M;
    cin >> N >> M;
    
    vector<int> left(M), right(M);
    for(int i = 0; i < M; ++i) {
        cin >> left[i] >> right[i];
    }
    
    vector<int> count(N + 1, 0);
    
    for(int i = 0; i < M; ++i) {
        count[left[i]]++;
        if(right[i] + 1 <= N) {
            count[right[i] + 1]--;
        }
    }
    
    for(int i = 1; i <= N; ++i) {
        count[i] += count[i - 1];
    }
    
    int result = 0;
    for(int i = 1; i <= N; ++i) {
        if(count[i] == M) {
            result++;
        }
    }
    
    cout << result << endl;
    
    return 0;
}
