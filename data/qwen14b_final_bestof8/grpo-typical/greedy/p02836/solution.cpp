#include <bits/stdc++.h>
using namespace std;

int main() {
    string S;
    cin >> S;

    int hug = 0;
    int ssize = S.size();
    int half_size = ssize / 2;

    // Process pairs of characters in parallel using SIMD
    for (int i = 0; i < half_size; i += 16) {
        __m128i chars1 = _mm_loadu_si128(reinterpret_cast<const __m128i*>(&S[i]));
        __m128i chars2 = _mm_loadu_si128(reinterpret_cast<const __m128i*>(&S[ssize - 1 - i]));

        // Compare characters
        __m128i cmp = _mm_cmpeq_epi8(chars1, chars2);

        // Count mismatches
        __m128i mask = _mm_set1_epi8(0xFF);
        __m128i not_cmp = _mm_andnot_si128(cmp, mask);
        __m128i sum = _mm_sad_epu8(not_cmp, _mm_setzero_si128());

        // Extract the sum of mismatches
        uint16_t sum16;
        _mm_storel_epi64(reinterpret_cast<__m128i*>(&sum16), sum);
        hug += sum16 & 0xFF;
    }

    // Handle remaining characters if the size is not a multiple of 16
    for (int i = (half_size / 16) * 16; i < half_size; ++i) {
        if (S[i] != S[ssize - 1 - i]) {
            hug++;
        }
    }

    cout << hug << '\n';
}
