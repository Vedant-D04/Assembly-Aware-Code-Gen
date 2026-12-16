#include <cstdio>
#include <vector>

using namespace std;

int n;
vector<int> a, b;

int main() {
    scanf("%d", &n);
    for (int i = 0; i < n; ++i) {
        int x;
        scanf("%d", &x);
        if (i % 2 == 0) {
            a.push_back(x);
        } else {
            b.push_back(x);
        }
    }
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
        for (int i = b.size() - 1; i >= 0; --i) {
            printf("%d ", b[i]);
        }
    }
    return 0;
}
