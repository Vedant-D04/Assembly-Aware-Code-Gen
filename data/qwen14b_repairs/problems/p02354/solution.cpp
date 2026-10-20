#include <climits>
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int N, S;
    cin >> N >> S;
    
    vector<int> a(N);
    for(int i = 0; i < N; ++i) {
        cin >> a[i];
    }
    
    int min_length = INT_MAX;
    int current_sum = 0;
    int start = 0;
    
    for(int end = 0; end < N; ++end) {
        current_sum += a[end];
        
        while(current_sum >= S) {
            min_length = min(min_length, end - start + 1);
            current_sum -= a[start];
            start++;
        }
    }
    
    if(min_length == INT_MAX) {
        cout << 0 << endl;
    } else {
        cout << min_length << endl;
    }
    
    return 0;
}
