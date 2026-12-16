#include <cstdio>
#include <vector>

using namespace std;

int n;
vector<int> a;

int main() {
    scanf("%d", &n);
    for (int i = 0; i < n; ++i) {
        int x;
        scanf("%d", &x);
        a.push_back(x);
    }
    if (n % 2 == 0) {
        for (int i = n - 1; i >= 0; --i) {
            printf("%d ", a[i]);
        }
    } else {
        for (int i = n - 1; i >= 0; --i) {
            printf("%d ", a[i]);
        }
    }
    return 0;
}
