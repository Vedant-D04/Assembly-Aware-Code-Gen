#include <cstdio>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    int n, k;
    scanf("%d %d", &n, &k);
    vector<int> T(k);
    for (int i = 0; i < k; ++i) {
        scanf("%d", &T[i]);
    }

    int max_subset = (1 << k) - 1;
    for (int mask = 0; mask <= max_subset; ++mask) {
        int subset_value = 0;
        vector<int> elements;
        for (int j = 0; j < k; ++j) {
            if (mask & (1 << j)) {
                subset_value |= (1 << T[j]);
                elements.push_back(T[j]);
            }
        }
        printf("%d:", subset_value);
        for (size_t j = 0; j < elements.size(); ++j) {
            if (j > 0) printf(" ");
            printf("%d", elements[j]);
        }
        printf("\n");
    }

    return 0;
}
