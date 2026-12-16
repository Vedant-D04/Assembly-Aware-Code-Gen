#include <bits/stdc++.h>
#include <immintrin.h> // For SIMD intrinsics
using namespace std;

int main() {
    string S;
    cin >> S;

    int hug = 0;
    int ssize = S.size();

    const int half_size = ssize / 2;
    const int remainder = ssize % 2;

    int i = 0;
    for (; i + 15 < half_size; i += 16) {
        __m256i chars1 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(&S[i]));
        __m256i chars2 = _mm256_loadu_si256(reinterpret_cast<const __m256i*>(&S[ssize - i - 1]));
        __m256i cmp = _mm256_cmpeq_epi8(chars1, chars2);
        __m256i mask = _mm256_set1_epi8(-1);
        __m256i not_cmp = _mm256_xor_si256(cmp, mask);
        hug += _mm256_movemask_epi8(not_cmp);
    }

    for (; i < half_size; ++i) {
        if (S[i] != S[ssize - i - 1]) {
            ++hug;
        }
    }

    cout << hug << '\n';
}
