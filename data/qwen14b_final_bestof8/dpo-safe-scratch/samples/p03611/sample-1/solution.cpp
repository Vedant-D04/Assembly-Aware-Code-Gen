#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    std::vector<int> A(N);
    for(int i = 0; i < N; ++i) {
        std::cin >> A[i];
    }

    std::unordered_map<int, int> freq;
    for(int i = 0; i < N; ++i) {
        freq[A[i]]++;
        if(A[i] > 0) {
            freq[A[i]-1]++;
        }
        if(A[i] < 99999) {
            freq[A[i]+1]++;
        }
    }

    int max_count = 0;
    for(const auto& pair : freq) {
        max_count = std::max(max_count, pair.second);
    }

    std::cout << max_count << std::endl;

    return 0;
}
