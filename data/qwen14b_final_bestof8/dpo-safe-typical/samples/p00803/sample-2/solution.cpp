#include <cstdio>
#include <algorithm>

using namespace std;

int table[97];

int main() {
    for (int i = 0; i < 96; i++) {
        table[i + 1] = (i + 1) * (i + 2) * (i + 3) / 6;
    }
    int a;
    while (scanf("%d", &a), a) {
        int ret = 0;
        int max_cubic = int(cbrt(a));
        for (int i = max_cubic; i >= 0; i--) {
            int cubic = i * i * i;
            if (cubic > a) continue;
            int remaining = a - cubic;
            int left = 0, right = 96;
            while (left < right) {
                int mid = (left + right) >> 1;
                if (table[mid] <= remaining) {
                    left = mid + 1;
                } else {
                    right = mid;
                }
            }
            ret = max(ret, cubic + table[left - 1]);
        }
        printf("%d\n", ret);
    }
}
