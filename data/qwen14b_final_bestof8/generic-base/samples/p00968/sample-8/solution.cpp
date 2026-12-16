#include <iostream>
#include <vector>
#include <string>
#include <algorithm>

bool compare_items(const std::string& a, const std::string& b) {
    int i = 0, j = 0;
    while (i < a.size() && j < b.size()) {
        bool is_digit_a = std::isdigit(a[i]);
        bool is_digit_b = std::isdigit(b[j]);
        
        if (is_digit_a && !is_digit_b) return true;
        if (!is_digit_a && is_digit_b) return false;
        
        if (is_digit_a && is_digit_b) {
            int num_a = std::stoi(a.substr(i));
            int num_b = std::stoi(b.substr(j));
            if (num_a != num_b) return num_a < num_b;
            // Find the end of the current number in both strings
            while (i < a.size() && std::isdigit(a[i])) ++i;
            while (j < b.size() && std::isdigit(b[j])) ++j;
            continue;
        }
        
        // Compare lexicographically
        while (i < a.size() && j < b.size() && a[i] == b[j]) {
            ++i;
            ++j;
        }
        if (i < a.size() && j < b.size()) return a[i] < b[j];
        if (i >= a.size()) return true;
        if (j >= b.size()) return false;
    }
    return i >= a.size();
}

int main() {
    int n;
    std::cin >> n;
    std::string s0;
    std::cin >> s0;
    std::vector<std::string> files(n);
    for (auto& file : files) std::cin >> file;
    
    for (const auto& file : files) {
        if (compare_items(file, s0)) std::cout << "-\n";
        else std::cout << "+\n";
    }
    return 0;
}
