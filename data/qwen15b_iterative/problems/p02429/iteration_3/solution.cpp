#include <iostream>
#include <vector>
#include <algorithm>

void printSubset(int num) {
    std::vector<int> subset;
    while (num > 0) {
        if (num & 1) {
            subset.push_back(num);
        }
        num >>= 1;
    }
    std::sort(subset.begin(), subset.end());
    for (int i = 0; i < subset.size(); ++i) {
        std::cout << subset[i];
        if (i < subset.size() - 1) {
            std::cout << " ";
        }
    }
    std::cout << std::endl;
}

int main() {
    int n, k;
    std::cin >> n >> k;
    std::vector<int> bits(k);
    for (int i = 0; i < k; ++i) {
        std::cin >> bits[i];
    }

    for (int i = 0; i < (1 << n); ++i) {
        if (std::bitset<32>(i).count() == k) {
            printSubset(i);
        }
    }

    return 0;
}
