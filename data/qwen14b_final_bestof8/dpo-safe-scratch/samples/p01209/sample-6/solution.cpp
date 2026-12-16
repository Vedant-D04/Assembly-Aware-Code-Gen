#include <iostream>
#include <string>
#include <cmath>

int main() {
    long long n, m;
    while (std::cin >> n >> m && !(n == 0 && m == 0)) {
        long long count = 0;
        long long currentPower = n;
        long long totalM = 0;
        
        // Convert M from base N to base 10
        std::string mStr = std::to_string(m);
        for (int i = mStr.size() - 1; i >= 0; --i) {
            if (mStr[i] >= 'A') {
                totalM += (mStr[i] - 'A' + 10) * std::pow(n, mStr.size() - 1 - i);
            } else {
                totalM += (mStr[i] - '0') * std::pow(n, mStr.size() - 1 - i);
            }
        }

        // Calculate the number of trailing zeros
        while (currentPower <= totalM) {
            count += totalM / currentPower;
            currentPower *= n;
        }

        std::cout << count << std::endl;
    }
    return 0;
}
