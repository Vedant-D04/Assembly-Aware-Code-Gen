#include <iostream>
#include <vector>
#include <cstdint>

using namespace std;

uint64_t state = 0;
vector<uint64_t> mask;

inline bool test(uint64_t state, int i) {
    return (state & (1ull << i)) != 0;
}

inline void set(uint64_t& state, uint64_t m) {
    state |= m;
}

inline void clear(uint64_t& state, uint64_t m) {
    state &= ~m;
}

inline void flip(uint64_t& state, uint64_t m) {
    state ^= m;
}

inline bool all(uint64_t state, uint64_t m) {
    return (state | ~m) == ~0ull;
}

inline bool any(uint64_t state, uint64_t m) {
    return (state & m) != 0;
}

inline bool none(uint64_t state, uint64_t m) {
    return (state & m) == 0;
}

inline int count(uint64_t state, uint64_t m) {
    return __builtin_popcountll(state & m);
}

inline uint64_t val(uint64_t state, uint64_t m) {
    return state & m;
}

int main() {
    int n;
    cin >> n;
    mask.resize(n);

    for (int j = 0; j < n; ++j) {
        int k;
        cin >> k;
        uint64_t m = 0;
        for (int i = 0; i < k; ++i) {
            int b;
            cin >> b;
            m |= (1ull << b);
        }
        mask[j] = m;
    }

    int q;
    cin >> q;

    while (q--) {
        int cmd, i;
        cin >> cmd >> i;
        switch (cmd) {
            case 0:
                cout << test(state, i) << '\n';
                break;
            case 1:
                set(state, mask[i]);
                break;
            case 2:
                clear(state, mask[i]);
                break;
            case 3:
                flip(state, mask[i]);
                break;
            case 4:
                cout << all(state, mask[i]) << '\n';
                break;
            case 5:
                cout << any(state, mask[i]) << '\n';
                break;
            case 6:
                cout << none(state, mask[i]) << '\n';
                break;
            case 7:
                cout << count(state, mask[i]) << '\n';
                break;
            case 8:
                cout << val(state, mask[i]) << '\n';
                break;
        }
    }
}
