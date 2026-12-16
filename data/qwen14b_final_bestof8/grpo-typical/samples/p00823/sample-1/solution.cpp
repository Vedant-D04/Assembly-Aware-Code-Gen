#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

struct I {
    int x;
    I() : x(-1) {}
    operator int() { return x; }
    void operator=(int r) { x = r; }
};

inline int parse_number(const char*& p) {
    int x = 0;
    while (isdigit(*p)) {
        x = x * 10 + (*p - '0');
        ++p;
    }
    return x > 0 ? x : 1;
}

int main() {
    char a[128], *p;
    int w, x, i;
    unordered_map<string, I> m;
    vector<int> v;
    while (scanf("%s", a), strcmp(a, "END_OF_FIRST_PART")) {
        scanf("%d", &w);
        m[a] = v.size();
        v.push_back(w);
    }

    while (scanf("%s", a), a[0] != '0') {
        vector<int> s(1, 0);
        for (p = a; *p;) {
            if (isupper(*p)) {
                if (islower(p[1])) {
                    i = m[string(p, 2)].x;
                    p += 2;
                } else {
                    i = m[string(p, 1)].x;
                    ++p;
                }
                if (i < 0) {
                    puts("UNKNOWN");
                    goto E;
                }
                x = parse_number(p);
                s.back() += x * v[i];
            } else if (*p == '(') {
                s.push_back(0);
                ++p;
            } else if (*p == ')') {
                ++p;
                x = parse_number(p);
                s.back() *= x;
                s[s.size() - 2] += s.back();
                s.pop_back();
            }
        }
        printf("%d\n", s[0]);
E:;
    }
    return 0;
}
