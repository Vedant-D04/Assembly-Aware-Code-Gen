#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

void add_to_heaps(int x, priority_queue<int> &max_heap, priority_queue<int, vector<int>, greater<int>> &min_heap) {
    if (max_heap.empty() || x <= max_heap.top()) {
        max_heap.push(x);
    } else {
        min_heap.push(x);
    }
    if (max_heap.size() > min_heap.size() + 1) {
        min_heap.push(max_heap.top());
        max_heap.pop();
    } else if (min_heap.size() > max_heap.size()) {
        max_heap.push(min_heap.top());
        min_heap.pop();
    }
}

int get_median(priority_queue<int> max_heap, priority_queue<int, vector<int>, greater<int>> min_heap) {
    if (max_heap.size() == min_heap.size()) {
        return max_heap.top();
    } else {
        return max_heap.top();
    }
}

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
    for (int l = 0; l < N; ++l) {
        priority_queue<int> max_heap;
        priority_queue<int, vector<int>, greater<int>> min_heap;
        for (int r = l; r < N; ++r) {
            add_to_heaps(a[r], max_heap, min_heap);
            medians.push_back(get_median(max_heap, min_heap));
        }
    }

    nth_element(medians.begin(), medians.begin() + medians.size() / 2, medians.end());
    cout << medians[medians.size() / 2] << '\n';

    return 0;
}
