#include <cstdio>
#include <vector>

using namespace std;

int main() {
    int n;
    scanf("%d", &n);

    // Preallocate vectors to their maximum size
    vector<int> a(n / 2 + n % 2);
    vector<int> b(n / 2);

    for (int i = 0; i < n; ++i) {
        int x;
        scanf("%d", &x);
        if (i % 2 == 0) {
            a[i / 2] = x;
        } else {
            b[i / 2] = x;
        }
    }

    // Print the result based on whether n is even or odd
    if (n % 2 == 0) {
        for (int i = b.size() - 1; i >= 0; --i) {
            printf("%d ", b[i]);
        }
        for (int i = a.size() - 1; i >= 0; --i) {
            printf("%d ", a[i]);
        }
    } else {
        for (int i = a.size() - 1; i >= 0; --i) {
            printf("%d ", a[i]);
        }
        for (int i = 0; i < b.size(); ++i) {
            printf("%d ", b[i]);
        }
    }

    return 0;
}
