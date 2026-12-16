#include <cstdio>
#include <vector>

using namespace std;

int n;
vector<int> a;

void reverse(vector<int>& v, int start, int end) {
    while (start < end) {
        swap(v[start], v[end]);
        ++start;
        --end;
    }
}

int main() {
    scanf("%d", &n);
    a.resize(n);
    for (int i = 0; i < n; ++i) {
        scanf("%d", &a[i]);
        if (i % 2 == 1) {
            reverse(a, 0, i);
        }
    }
    if (n % 2 == 1) {
        reverse(a, 0, n - 1);
    }
    for (int i = 0; i < n; ++i) {
        printf("%d ", a[i]);
    }
    return 0;
}
