#include <iostream>
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> a(n);
    for(int i = 0; i < n; ++i){
        cin >> a[i];
    }
    
    priority_queue<int> maxHeap; // Max-heap for the lower half
    priority_queue<int, vector<int>, greater<int>> minHeap; // Min-heap for the upper half
    
    // To store all medians
    vector<int> medians;
    
    for(int i = 0; i < n; ++i){
        if(maxHeap.empty() || a[i] <= maxHeap.top()){
            maxHeap.push(a[i]);
        } else {
            minHeap.push(a[i]);
        }
        
        // Balance the heaps
        if(maxHeap.size() > minHeap.size() + 1){
            minHeap.push(maxHeap.top());
            maxHeap.pop();
        } else if(minHeap.size() > maxHeap.size()){
            maxHeap.push(minHeap.top());
            minHeap.pop();
        }
        
        // The median of the current subarray [0, i]
        if(maxHeap.size() == minHeap.size()){
            medians.push_back((maxHeap.top() + minHeap.top()) / 2);
        } else {
            medians.push_back(maxHeap.top());
        }
    }
    
    // Now, we need to find the median of the 'medians' array
    nth_element(medians.begin(), medians.begin() + medians.size() / 2, medians.end());
    cout << medians[medians.size() / 2] << endl;
    
    return 0;
}
