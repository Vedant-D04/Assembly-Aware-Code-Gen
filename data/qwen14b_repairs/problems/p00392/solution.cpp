#include <functional>
#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>

using namespace std;

// Function to find the greatest common divisor (GCD)
int gcd(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

// Function to check if the sequence is coprime-sortable
bool isCoprimeSortable(const vector<int>& arr) {
    int n = arr.size();
    vector<int> sortedArr = arr;
    sort(sortedArr.begin(), sortedArr.end());

    // Create a union-find data structure to manage connected components
    vector<int> parent(n);
    for (int i = 0; i < n; ++i) {
        parent[i] = i;
    }

    // Find function with path compression
    std::function<int(int)> find = [&](int x) -> int {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);
        }
        return parent[x];
    };

    // Union function
    auto unite = [&](int x, int y) {
        int rootX = find(x);
        int rootY = find(y);
        if (rootX != rootY) {
            parent[rootX] = rootY;
        }
    };

    // Check for common prime factors and unite elements
    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (gcd(arr[i], arr[j]) > 1) {
                unite(i, j);
            }
        }
    }

    // Check if all elements in the same connected component can be sorted
    vector<bool> visited(n, false);
    for (int i = 0; i < n; ++i) {
        if (!visited[i]) {
            vector<int> component;
            for (int j = i; j < n; ++j) {
                if (find(j) == find(i)) {
                    component.push_back(arr[j]);
                }
            }
            sort(component.begin(), component.end());
            for (int j = 0; j < component.size(); ++j) {
                if (component[j] != sortedArr[find(i) * component.size() + j]) {
                    return false;
                }
            }
            for (int j = i; j < n; ++j) {
                if (find(j) == find(i)) {
                    visited[j] = true;
                }
            }
        }
    }

    return true;
}

int main() {
    int N;
    cin >> N;
    vector<int> arr(N);
    for (int i = 0; i < N; ++i) {
        cin >> arr[i];
    }

    if (isCoprimeSortable(arr)) {
        cout << "1" << endl;
    } else {
        cout << "0" << endl;
    }

    return 0;
}
