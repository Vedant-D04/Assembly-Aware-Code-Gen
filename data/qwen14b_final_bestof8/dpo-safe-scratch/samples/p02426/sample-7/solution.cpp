#include <iostream>
#include <vector>
#include <string>

using namespace std;

typedef unsigned long long ull;

ull masks[10];
ull state = 0;

void setMask(int idx, const vector<int>& onBits) {
    ull mask = 0;
    for (int bit : onBits) {
        mask |= (1ULL << bit);
    }
    masks[idx] = mask;
}

void test(int i) {
    cout << ((state & (1ULL << i)) ? 1 : 0) << endl;
}

void set(int m) {
    state |= masks[m];
}

void clear(int m) {
    state &= ~masks[m];
}

void flip(int m) {
    state ^= masks[m];
}

void all(int m) {
    cout << ((state & masks[m]) == masks[m]) << endl;
}

void any(int m) {
    cout << ((state & masks[m]) != 0) << endl;
}

void none(int m) {
    cout << ((state & masks[m]) == 0) << endl;
}

void count(int m) {
    ull maskedState = state & masks[m];
    int cnt = 0;
    while (maskedState) {
        cnt += maskedState & 1;
        maskedState >>= 1;
    }
    cout << cnt << endl;
}

void val(int m) {
    ull maskedState = state & masks[m];
    cout << maskedState << endl;
}

int main() {
    int n;
    cin >> n;
    
    for (int i = 0; i < n; ++i) {
        int k;
        cin >> k;
        vector<int> onBits(k);
        for (int j = 0; j < k; ++j) {
            cin >> onBits[j];
        }
        setMask(i, onBits);
    }
    
    int q;
    cin >> q;
    
    for (int i = 0; i < q; ++i) {
        int op, m;
        cin >> op >> m;
        
        switch (op) {
            case 0: test(m); break;
            case 1: set(m); break;
            case 2: clear(m); break;
            case 3: flip(m); break;
            case 4: all(m); break;
            case 5: any(m); break;
            case 6: none(m); break;
            case 7: count(m); break;
            case 8: val(m); break;
        }
    }
    
    return 0;
}
