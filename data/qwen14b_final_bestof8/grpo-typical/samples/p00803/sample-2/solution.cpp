#include <stdio.h>
#include <algorithm>

using namespace std;

int main() {
    int max_value = 151200;
    int cubic_numbers[54]; // Since 53^3 = 148877 < 151200 < 54^3 = 157464
    int tetrahedral_numbers[97]; // Since 96^3/6 = 147440 < 151200 < 97^3/6 = 154729

    // Precompute cubic numbers
    for (int i = 0; i <= 53; ++i) {
        cubic_numbers[i] = i * i * i;
    }

    // Precompute tetrahedral numbers
    for (int i = 0; i <= 96; ++i) {
        tetrahedral_numbers[i] = i * (i + 1) * (i + 2) / 6;
    }

    int a;
    while (scanf("%d", &a), a) {
        int ret = 0;
        for (int i = 0; i <= 53; ++i) {
            int remaining = a - cubic_numbers[i];
            if (remaining < 0) break;
            int j = std::lower_bound(tetrahedral_numbers, tetrahedral_numbers + 97, remaining) - tetrahedral_numbers;
            if (j > 0 && tetrahedral_numbers[j - 1] <= remaining) {
                ret = max(ret, cubic_numbers[i] + tetrahedral_numbers[j - 1]);
            }
        }
        printf("%d\n", ret);
    }
}
