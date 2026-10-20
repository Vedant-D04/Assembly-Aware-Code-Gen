#include <iostream>
#include <vector>
#include <deque>

using namespace std;

int main() {
    int N, L;
    cin >> N >> L;
    
    vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }
    
    deque<int> dq;
    vector<int> result;
    
    for (int i = 0; i < N; ++i) {
        // Remove elements not within the sliding window
        if (!dq.empty() && dq.front() == i - L) {
            dq.pop_front();
        }
        
        // Remove elements greater than the current element
        while (!dq.empty() && a[dq.back()] > a[i]) {
            dq.pop_back();
        }
        
        // Add the current element's index to the deque
        dq.push_back(i);
        
        // The first element in the deque is the minimum of the current window
        if (i >= L - 1) {
            result.push_back(a[dq.front()]);
        }
    }
    
    // Print the result
    for (size_t i = 0; i < result.size(); ++i) {
        cout << result[i];
        if (i < result.size() - 1) {
            cout << " ";
        }
    }
    cout << endl;
    
    return 0;
}
