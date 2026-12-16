#include <iostream>
#include <string>

int main() {
    int N;
    std::cin >> N;
    
    while (N--) {
        std::string a, b;
        std::cin >> a >> b;
        
        if (a.size() > 80 || b.size() > 80) {
            std::cout << "overflow\n";
            continue;
        }
        
        std::string result;
        int carry = 0;
        int maxSize = std::max(a.size(), b.size());
        
        // Pad the shorter string with leading zeros
        a.insert(0, maxSize - a.size(), '0');
        b.insert(0, maxSize - b.size(), '0');
        
        for (int i = maxSize - 1; i >= 0; --i) {
            int sum = (a[i] - '0') + (b[i] - '0') + carry;
            result.push_back(sum % 10 + '0');
            carry = sum / 10;
        }
        
        if (carry) {
            result.push_back(carry + '0');
        }
        
        // Remove leading zeros
        while (result.size() > 1 && result.back() == '0') {
            result.pop_back();
        }
        
        if (result.size() > 80) {
            std::cout << "overflow\n";
        } else {
            std::reverse(result.begin(), result.end());
            std::cout << result << "\n";
        }
    }
    
    return 0;
}
