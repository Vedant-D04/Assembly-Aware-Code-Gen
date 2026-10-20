#include <iostream>
#include <vector>
#include <string>

std::string formatCitations(const std::vector<int>& pages) {
    if (pages.empty()) return "";
    
    std::string result;
    int start = pages[0];
    int end = pages[0];
    
    for (size_t i = 1; i < pages.size(); ++i) {
        if (pages[i] == end + 1) {
            end = pages[i];
        } else {
            if (start == end) {
                result += std::to_string(start) + " ";
            } else {
                result += std::to_string(start) + "-" + std::to_string(end) + " ";
            }
            start = end = pages[i];
        }
    }
    
    if (start == end) {
        result += std::to_string(start);
    } else {
        result += std::to_string(start) + "-" + std::to_string(end);
    }
    
    return result;
}

int main() {
    int n;
    while (std::cin >> n && n != 0) {
        std::vector<int> pages(n);
        for (int i = 0; i < n; ++i) {
            std::cin >> pages[i];
        }
        std::cout << formatCitations(pages) << std::endl;
    }
    return 0;
}
