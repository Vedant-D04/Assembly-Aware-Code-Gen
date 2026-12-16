#include <iostream>
#include <string>

int main() {
    int H, W, N;
    std::cin >> H >> W >> N;
    int sx, sy;
    std::cin >> sx >> sy;
    std::string S, T;
    std::cin >> S >> T;

    int l = 0, r = W + 1, u = 0, d = H + 1;

    for (int i = N - 1; i >= 0; --i) {
        char t = T[i];
        char s = S[i];

        // Update bounds based on Aoki's move
        if (t == 'L') r = std::min(r + 1, W + 1);
        if (t == 'R') l = std::max(l - 1, 0);
        if (t == 'U') d = std::min(d + 1, H + 1);
        if (t == 'D') u = std::max(u - 1, 0);

        // Update bounds based on Takahashi's move
        if (s == 'L') l = std::min(l + 1, W);
        if (s == 'R') r = std::max(r - 1, 1);
        if (s == 'U') u = std::min(u + 1, H);
        if (s == 'D') d = std::max(d - 1, 1);
    }

    if (l < sy && sy < r && u < sx && sx < d) {
        std::cout << "YES";
    } else {
        std::cout << "NO";
    }

    return 0;
}
