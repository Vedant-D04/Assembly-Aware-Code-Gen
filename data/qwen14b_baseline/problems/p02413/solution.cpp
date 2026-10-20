#include <iostream>
#include <vector>

int main() {
    int r, c;
    std::cin >> r >> c;

    std::vector<std::vector<int>> table(r, std::vector<int>(c));
    std::vector<int> row_sums(r, 0);
    std::vector<int> col_sums(c, 0);
    int total_sum = 0;

    // Read the table and calculate row sums and column sums
    for (int i = 0; i < r; ++i) {
        for (int j = 0; j < c; ++j) {
            std::cin >> table[i][j];
            row_sums[i] += table[i][j];
            col_sums[j] += table[i][j];
            total_sum += table[i][j];
        }
    }

    // Print the table with row sums
    for (int i = 0; i < r; ++i) {
        for (int j = 0; j < c; ++j) {
            std::cout << table[i][j] << " ";
        }
        std::cout << row_sums[i] << "\n";
    }

    // Print the column sums
    for (int j = 0; j < c; ++j) {
        std::cout << col_sums[j] << " ";
    }
    std::cout << total_sum << "\n";

    return 0;
}
