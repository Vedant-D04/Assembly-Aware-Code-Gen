#include <cstdio>
#include <algorithm>
using namespace std;

int table[97];

int main() {
    for (int i = 0; i < 96; ++i) {
        table[i + 1] = (i + 1) * (i + 2) * (i + 3) / 6;
    }
    
    int a;
    while (scanf("%d", &a) && a > 0) {
        int max_cube_root = cbrt(a);
        int result = 0;
        
        for (int i = 0; i <= max_cube_root; ++i) {
            int cube = i * i * i;
            int target = a - cube;
            int j = upper_bound(table, table + 97, target) - table - 1;
            int tetrahedral = table[j];
            result = max(result, cube + tetrahedral);
        }
        
        printf("%d\n", result);
    }
    
    return 0;
}
