#include <cstdio>
#include <vector>

int main() {
    int n;
    scanf("%d", &n);

    std::vector<int> a, b;
    a.reserve(n / 2 + n % 2); // Preallocate memory for vector a
    b.reserve(n / 2);         // Preallocate memory for vector b

    for (int i = 1; i <= n; ++i) {
        int x;
        scanf("%d", &x);
        if (i % 2 == 1) {
            a.push_back(x);
        } else {
            b.push_back(x);
        }
    }

    if (n % 2 == 0) {
        for (auto it = b.rbegin(); it != b.rend(); ++it) {
            printf("%d ", *it);
        }
        for (auto it = a.rbegin(); it != a.rend(); ++it) {
            printf("%d ", *it);
        }
    } else {
        for (auto it = a.rbegin(); it != a.rend(); ++it) {
            printf("%d ", *it);
        }
        for (auto it = b.rbegin(); it != b.rend(); ++it) {
            printf("%d ", *it);
        }
    }

    return 0;
}
