#include <iostream>
#include <vector>

using namespace std;

class BitFlag {
private:
    uint64_t state;

public:
    BitFlag() : state(0) {}

    void test(int i) {
        cout << ((state & (1ULL << i)) ? 1 : 0) << endl;
    }

    void set(int i) {
        state |= (1ULL << i);
    }

    void clear(int i) {
        state &= ~(1ULL << i);
    }

    void flip(int i) {
        state ^= (1ULL << i);
    }

    void all() {
        cout << (state == UINT64_MAX ? 1 : 0) << endl;
    }

    void any() {
        cout << (state != 0 ? 1 : 0) << endl;
    }

    void none() {
        cout << (state == 0 ? 1 : 0) << endl;
    }

    void count() {
        cout << __builtin_popcountll(state) << endl;
    }

    void val() {
        cout << state << endl;
    }
};

int main() {
    int q;
    cin >> q;
    BitFlag bf;
    while (q--) {
        int op, i;
        cin >> op;
        if (op >= 0 && op <= 3) {
            cin >> i;
        }
        switch (op) {
            case 0: bf.test(i); break;
            case 1: bf.set(i); break;
            case 2: bf.clear(i); break;
            case 3: bf.flip(i); break;
            case 4: bf.all(); break;
            case 5: bf.any(); break;
            case 6: bf.none(); break;
            case 7: bf.count(); break;
            case 8: bf.val(); break;
        }
    }
    return 0;
}
