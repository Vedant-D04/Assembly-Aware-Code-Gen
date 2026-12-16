#include <iostream>
#include <algorithm>
#include <emmintrin.h>
#include <immintrin.h>
using namespace std;
static const int MAX = 200000;

int main(int argc, char const *argv[])
{
    int R[MAX], n;
    __m256i v_min = _mm256_set1_epi32(2000000000);
    __m256i v_max = _mm256_set1_epi32(-2000000000);

    cin >> n;
    for (int i = 0; i < n; i++) { cin >> R[i]; }

    int maxv = -2000000000;
    int minimum = R[0];
    
    // Process 8 elements at a time
    for (int i = 1; i <= n - 8; i += 8)
    {
        __m256i v_R = _mm256_loadu_si256((__m256i*)&R[i]);
        v_min = _mm256_min_epi32(v_min, v_R);
        v_max = _mm256_max_epi32(v_max, _mm256_sub_epi32(v_R, v_min));
    }

    // Handle remaining elements
    for (int i = n - n % 8; i < n; i++)
    {
        maxv = max(maxv, R[i] - minimum);
        minimum = min(minimum, R[i]);
    }

    // Reduce the v_max vector to a single maximum value
    int temp[8];
    _mm256_storeu_si256((__m256i*)temp, v_max);
    for (int i = 0; i < 8; i++)
    {
        maxv = max(maxv, temp[i]);
    }

    cout << maxv << '\n';

    return 0;
}
