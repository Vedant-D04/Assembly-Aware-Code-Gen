#include <bits/stdc++.h>
#include <immintrin.h>
using namespace std;

int main() {
    string S;
    cin >> S;

    int hug = 0;
    int ssize = S.size();

    // Calculate ssize / 2 only once
    int half_size = ssize / 2;

    // Use SIMD to process multiple characters at once
    __m128i mask = _mm_set_epi8(0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF,
                                0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0x00);

    for (int i = 0; i < half_size; i += 16) {
        if (i + 16 >= half_size) {
            // Process remaining elements if less than 16
            for (int j = i; j < half_size; ++j) {
                if (S[j] != S[ssize - 1 - j]) {
                    ++hug;
                }
            }
            break;
        }

        __m128i chars1 = _mm_loadu_si128((__m128i*)&S[i]);
        __m128i chars2 = _mm_loadu_si128((__m128i*)&S[ssize - 1 - i]);

        // Reverse the second set of characters
        chars2 = _mm_shuffle_epi8(chars2, mask);

        // Compare the two sets of characters
        __m128i cmp = _mm_cmpeq_epi8(chars1, chars2);

        // Count the number of non-equal characters
        __m128i neq = _mm_cmplt_epi8(cmp, _mm_setzero_si128());
        int cnt = _mm_popcnt_u32(_mm_movemask_epi8(neq));

        hug += cnt;
    }

    cout << hug << '\n';
}
