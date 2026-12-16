#include <iostream>
#include <vector>
#include <immintrin.h>

#define N 100000

int main() {
    int n;
    std::cin >> n;
    
    alignas(32) int a[N], b[N], need[N], amari[N];
    int asum = 0, bsum = 0;
    int needcnt = 0, amaricnt = 0;
    
    // Read input vectors
    for(int i = 0; i < n; ++i){
        std::cin >> a[i];
        std::cin >> b[i];
        asum += a[i];
        bsum += b[i];
    }

    if(asum < bsum){
        std::cout << "-1\n";
        return 0;
    }

    // Process vectors using SIMD
    __m256i zero = _mm256_setzero_si256();
    for(int i = 0; i < n; i += 8){
        __m256i va = _mm256_loadu_si256((__m256i*)&a[i]);
        __m256i vb = _mm256_loadu_si256((__m256i*)&b[i]);
        
        __m256i cmp = _mm256_cmpgt_epi32(va, vb);
        __m256i diff = _mm256_sub_epi32(va, vb);
        
        __m256i mask = _mm256_cmpgt_epi32(zero, diff);
        __m256i masked_diff = _mm256_andnot_si256(mask, diff);
        __m256i masked_zero = _mm256_and_si256(mask, zero);
        
        _mm256_storeu_si256((__m256i*)&need[needcnt], _mm256_or_si256(_mm256_loadu_si256((__m256i*)&need[needcnt]), masked_diff));
        _mm256_storeu_si256((__m256i*)&amari[amaricnt], _mm256_or_si256(_mm256_loadu_si256((__m256i*)&amari[amaricnt]), masked_zero));
        
        needcnt += 8;
        amaricnt += 8;
    }
    
    for(int i = n - n % 8; i < n; ++i){
        if(a[i] < b[i]){
            need[needcnt++] = b[i] - a[i];
        } else if(a[i] > b[i]){
            amari[amaricnt++] = a[i] - b[i];
        }
    }
    
    std::sort(amari, amari + amaricnt, std::greater<int>());
    
    int needsum = 0;
    for(int i = 0; i < needcnt; ++i){
        needsum += need[i];
    }
    
    int ans = needcnt;
    for(int i = 0; i < amaricnt; ++i){
        if(needsum > 0){
            needsum -= amari[i];
            ans++;
        } else {
            break;
        }
    }
    
    if(needsum > 0){
        std::cout << "-1\n";
    } else {
        std::cout << ans << "\n";
    }
    
    return 0;
}
