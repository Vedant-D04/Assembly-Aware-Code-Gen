#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

struct MedianFinder {
    vector<int> left, right;
    
    void add(int x) {
        if (left.empty() || x <= left.front()) {
            left.push_back(x);
            push_heap(left.begin(), left.end());
        } else {
            right.push_back(x);
            push_heap(right.begin(), right.end(), greater<int>());
        }
        
        if (left.size() > right.size() + 1) {
            pop_heap(left.begin(), left.end());
            int val = left.back();
            left.pop_back();
            right.push_back(val);
            push_heap(right.begin(), right.end(), greater<int>());
        } else if (right.size() > left.size()) {
            pop_heap(right.begin(), right.end(), greater<int>());
            int val = right.back();
            right.pop_back();
            left.push_back(val);
            push_heap(left.begin(), left.end());
        }
    }
    
    int getMedian() {
        return left.front();
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int N;
    cin >> N;
    vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        cin >> a[i];
    }
    
    vector<int> medians;
    for (int i = 0; i < N; ++i) {
        MedianFinder mf;
        for (int j = i; j < N; ++j) {
            mf.add(a[j]);
            medians.push_back(mf.getMedian());
        }
    }
    
    nth_element(medians.begin(), medians.begin() + medians.size() / 2, medians.end());
    cout << medians[medians.size() / 2] << '\n';
    
    return 0;
}
