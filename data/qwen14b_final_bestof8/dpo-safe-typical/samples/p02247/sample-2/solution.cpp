#include <iostream>
#include <cstring>

int main() {
    char T[1001], P[1001];
    std::cin >> T >> P;
    
    int n = strlen(T);
    int m = strlen(P);
    
    if (m > n) return 0;
    
    const char* t = T;
    const char* p = P;
    
    for (int i = 0; i <= n - m; ++i) {
        const char* t1 = t + i;
        const char* p1 = p;
        
        // Unrolled loop for better performance
        if (m >= 4 && *(t1++) != *(p1++) || *(t1++) != *(p1++) || 
            *(t1++) != *(p1++) || *(t1++) != *(p1++))
            continue;
        
        while (*t1 == *p1) {
            ++t1;
            ++p1;
        }
        
        if (p1 - p == m)
            std::cout << i << '\n';
    }
}
