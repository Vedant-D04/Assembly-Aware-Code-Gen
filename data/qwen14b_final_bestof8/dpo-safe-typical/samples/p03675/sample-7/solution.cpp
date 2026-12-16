#include <cstdio>
#include <vector>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);
    
    vector<int> v(n);
    for (int i = 0; i < n; ++i) {
        scanf("%d", &v[i]);
    }
    
    // Perform the operations
    for (int i = 1; i < n; ++i) {
        if (i % 2 == 1) {
            // Reverse the sequence up to the current element
            for (int j = 0; j < i / 2 + 1; ++j) {
                swap(v[j], v[i - j]);
            }
        }
    }
    
    // Print the result
    for (int i = 0; i < n; ++i) {
        printf("%d ", v[i]);
    }
    printf("\n");
    
    return 0;
}
