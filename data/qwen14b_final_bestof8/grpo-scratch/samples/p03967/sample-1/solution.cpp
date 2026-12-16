#include <iostream>
#include <string>
#include <vector>

int main() {
    std::string s;
    std::cin >> s;

    int n = s.size();
    std::vector<int> rock_count(n + 1, 0);
    std::vector<int> paper_count(n + 1, 0);

    // Calculate the prefix sums for rock and paper counts
    for (int i = 0; i < n; ++i) {
        if (s[i] == 'g') {
            rock_count[i + 1] = rock_count[i] + 1;
            paper_count[i + 1] = paper_count[i];
        } else {
            rock_count[i + 1] = rock_count[i];
            paper_count[i + 1] = paper_count[i] + 1;
        }
    }

    int max_score = 0;

    // Try all possible strategies
    for (int i = 0; i <= n; ++i) {
        int rock_used = i;
        int paper_used = rock_count[n] - rock_count[i];

        int wins = 0;
        int losses = 0;

        for (int j = 0; j < n; ++j) {
            if (rock_used > 0 && s[j] == 'p') {
                ++wins;
                --rock_used;
            } else if (paper_used > 0 && s[j] == 'g') {
                ++wins;
                --paper_used;
            } else if (s[j] == 'g') {
                ++losses;
            } else {
                ++losses;
            }
        }

        max_score = std::max(max_score, wins - losses);
    }

    std::cout << max_score << std::endl;

    return 0;
}
