#include <iostream>
#include <vector>
#include <algorithm>

const int N = 1001;

int fibonacci_mod(int n) {
    if (n == 0 || n == 1) return 1;
    int a = 1, b = 1;
    for (int i = 2; i <= n; ++i) {
        int next = (a + b) % N;
        a = b;
        b = next;
    }
    return b;
}

int count_connected_subsets(int V, int d) {
    std::vector<int> fib_labels(V);
    for (int i = 0; i < V; ++i) {
        fib_labels[i] = fibonacci_mod(i);
    }

    std::sort(fib_labels.begin(), fib_labels.end());

    int count = 0;
    for (int i = 0; i < V; ++i) {
        if (i == 0 || fib_labels[i] - fib_labels[i - 1] >= d) {
            ++count;
        }
    }

    return count;
}

int main() {
    int V, d;
    while (std::cin >> V >> d) {
        std::cout << count_connected_subsets(V, d) << std::endl;
    }
    return 0;
}
