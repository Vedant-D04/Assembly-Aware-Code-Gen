#include <iostream>
#include <vector>
#include <unordered_map>
#include <algorithm>

int main() {
    int N;
    std::cin >> N;
    std::vector<int> a(N);
    for (int i = 0; i < N; ++i) {
        std::cin >> a[i];
    }

    // Create a frequency map for the original array
    std::unordered_map<int, int> freq;
    for (int num : a) {
        freq[num]++;
    }

    // Create a frequency map for the modified array
    std::unordered_map<int, int> modified_freq(freq.begin(), freq.end());

    // Iterate over all possible values of X
    int max_count = 0;
    for (const auto& [num, count] : freq) {
        // For each number, consider increasing or decreasing it by 1
        int current_max = count;
        if (freq.find(num + 1) != freq.end()) {
            current_max = std::max(current_max, count + freq[num + 1]);
        }
        if (freq.find(num - 1) != freq.end()) {
            current_max = std::max(current_max, count + freq[num - 1]);
        }
        max_count = std::max(max_count, current_max);
    }

    // Now consider the case where we might need to adjust more than one element
    // We will use a sliding window approach to find the maximum frequency of any contiguous subarray
    // that can be formed by adding or subtracting 1 to the elements
    std::vector<int> sorted_a = a;
    std::sort(sorted_a.begin(), sorted_a.end());
    std::unordered_map<int, int> window_freq;
    int left = 0;
    int current_max_window = 0;

    for (int right = 0; right < N; ++right) {
        window_freq[sorted_a[right]]++;
        current_max_window = std::max(current_max_window, window_freq[sorted_a[right]]);

        // Check if we can expand the window by including the next number
        if (right + 1 < N && (sorted_a[right + 1] == sorted_a[right] + 1 || sorted_a[right + 1] == sorted_a[right])) {
            continue;
        }

        // Update the maximum count
        max_count = std::max(max_count, current_max_window);

        // Slide the window
        while (left <= right) {
            window_freq[sorted_a[left]]--;
            left++;
            if (window_freq[sorted_a[left - 1]] == 0) {
                window_freq.erase(sorted_a[left - 1]);
            }
            if (window_freq.empty() || (sorted_a[left] > sorted_a[left - 1] + 1)) {
                break;
            }
        }
    }

    std::cout << max_count << std::endl;
    return 0;
}
