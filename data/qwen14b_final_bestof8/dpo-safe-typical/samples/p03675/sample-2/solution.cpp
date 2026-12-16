#include <cstdio>
#include <deque>
using namespace std;

int main() {
    int n;
    scanf("%d", &n);

    deque<int> a, b;
    bool toggle = true; // Start with appending to 'a'

    for (int i = 0; i < n; ++i) {
        int x;
        scanf("%d", &x);
        if (toggle) {
            a.push_back(x);
        } else {
            b.push_front(x);
        }
        toggle = !toggle; // Alternate between 'a' and 'b'
    }

    // Print 'b' followed by 'a'
    if (n % 2 == 0) {
        for (auto it = b.rbegin(); it != b.rend(); ++it) {
            printf("%d ", *it);
        }
        for (auto it = a.begin(); it != a.end(); ++it) {
            printf("%d ", *it);
        }
    } else {
        for (auto it = a.rbegin(); it != a.rend(); ++it) {
            printf("%d ", *it);
        }
        for (auto it = b.begin(); it != b.end(); ++it) {
            printf("%d ", *it);
        }
    }

    return 0;
}
