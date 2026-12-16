#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

struct I { int x; I() : x(-1) {} operator int() { return x; } void operator=(int r) { x = r; } };

int main() {
    char a[128], *p;
    int w, x, i;
    unordered_map<string, I> m;
    vector<int> v;

    // Read atomic weights into the map
    while (scanf("%s", a), strcmp(a, "END_OF_FIRST_PART")) {
        scanf("%d", &w);
        m[string(a)] = v.size();
        v.push_back(w);
    }

    // Process each molecular formula
    while (scanf("%s", a), a[0] != '0') {
        long long total_weight = 0;
        vector<long long> stack;
        stack.push_back(0);

        for (p = a; *p;) {
            if (isupper(*p)) {
                string atom;
                atom += *p++;
                if (islower(*p)) {
                    atom += *p++;
                }
                auto it = m.find(atom);
                if (it == m.end()) {
                    printf("UNKNOWN\n");
                    goto next_formula;
                }
                i = it->second;
                if (*p >= '0' && *p <= '9') {
                    x = *p++ - '0';
                    if (*p >= '0' && *p <= '9') {
                        x = x * 10 + *p++ - '0';
                    }
                } else {
                    x = 1;
                }
                stack.back() += x * v[i];
            } else if (*p == '(') {
                stack.push_back(0);
                ++p;
            } else if (*p == ')') {
                ++p;
                long long weight = stack.back();
                stack.pop_back();
                if (*p >= '0' && *p <= '9') {
                    x = *p++ - '0';
                    if (*p >= '0' && *p <= '9') {
                        x = x * 10 + *p++ - '0';
                    }
                } else {
                    x = 1;
                }
                stack.back() += weight * x;
            }
        }
        printf("%lld\n", stack[0]);
next_formula:;
    }
    return 0;
}
