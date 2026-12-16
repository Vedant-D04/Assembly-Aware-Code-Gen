#include <cstdio>
#include <vector>
using namespace std;

int n;
vector<int> b;

int main() {
    scanf("%d", &n);
    for (int i = 0; i < n; ++i) {
        int x;
        scanf("%d", &x);
        if (i % 2 == 0) {
            b.push_back(x);
        } else {
            b.insert(b.begin(), x);
        }
    }
    for (int i = 0; i < n; ++i) {
        printf("%d ", b[i]);
    }
    return 0;
}
