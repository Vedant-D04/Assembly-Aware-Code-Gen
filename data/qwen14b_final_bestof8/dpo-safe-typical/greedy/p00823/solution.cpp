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
    return x;
}

int main() {
    char a[128], *p;
    int w, x, i;
    unordered_map<string, I> m;
    vector<int> v;
    while (scanf("%s", a), strcmp(a, "END_OF_FIRST_PART")) {
        scanf("%d", &w);
        m[string(a)] = v.size();
        v.push_back(w);
    }

    while (scanf("%s", a), a[0] != '0') {
        vector<int> s;
        s.push_back(0);
        for (p = a; *p;) {
            if (isupper(*p)) {
                string atom;
                if (islower(p[1])) {
                    atom = string(p, 2);
                    p += 2;
                } else {
                    atom = string(p, 1);
                    ++p;
                }
                auto it = m.find(atom);
                if (it == m.end()) {
                    puts("UNKNOWN");
                    goto E;
                }
                i = it->second;
                if (isdigit(*p)) {
                    x = parse_number(p);
                } else {
                    x = 1;
                }
                s.back() += x * v[i];
            } else if (*p == '(') {
                s.push_back(0);
                ++p;
            } else if (*p == ')') {
                ++p;
                int w = s.back();
                s.pop_back();
                if (isdigit(*p)) {
                    x = parse_number(p);
                } else {
                    x = 1;
                }
                s.back() += w * x;
            }
        }
        printf("%d\n", s[0]);
E:;
    }
    return 0;
}
