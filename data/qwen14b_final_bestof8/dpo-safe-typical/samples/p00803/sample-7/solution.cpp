#include <cstdio>
#include <algorithm>
using namespace std;

const int MAX_N = 96;
int cubes[MAX_N], tetras[MAX_N];

void precompute() {
    for (int i = 0; i <= MAX_N; ++i) {
        cubes[i] = i * i * i;
        tetras[i] = i * (i + 1) * (i + 2) / 6;
    }
}

int find_max_sum(int x) {
    int max_sum = 0;
    int i = 0;
    while (cubes[i] <= x) {
        int remaining = x - cubes[i];
        int left = 0, right = MAX_N;
        while (left < right) {
            int mid = (left + right + 1) / 2;
            if (tetras[mid] <= remaining) {
                left = mid;
            } else {
                right = mid - 1;
            }
        }
        max_sum = max(max_sum, cubes[i] + tetras[left]);
        ++i;
    }
    return max_sum;
}

int main() {
    precompute();
    int a;
    while (scanf("%d", &a) && a > 0) {
        printf("%d\n", find_max_sum(a));
    }
    return 0;
}
