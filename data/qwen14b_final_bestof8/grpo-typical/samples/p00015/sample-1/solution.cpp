#include <iostream>
#include <cstring>

int main() {
    int n;
    std::cin >> n;

    while (n--) {
        char s1[101], s2[101];
        std::cin >> s1 >> s2;

        int carry = 0;
        int len1 = std::strlen(s1);
        int len2 = std::strlen(s2);
        int maxlen = std::max(len1, len2);
        char ans[102];
        int anslen = 0;

        for (size_t i = 0; i < maxlen; ++i) {
            int sum = carry;
            if (i < len1) sum += s1[len1 - 1 - i] - '0';
            if (i < len2) sum += s2[len2 - 1 - i] - '0';
            ans[anslen++] = '0' + sum % 10;
            carry = sum / 10;
        }

        if (carry != 0) ans[anslen++] = '0' + carry;

        // Reverse the answer string manually
        for (int i = 0; i < anslen / 2; ++i) {
            char temp = ans[i];
            ans[i] = ans[anslen - 1 - i];
            ans[anslen - 1 - i] = temp;
        }

        if (anslen <= 80) std::cout << ans << '\n';
        else std::cout << "overflow" << '\n';
    }

    return 0;
}
