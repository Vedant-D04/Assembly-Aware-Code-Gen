#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <string>
#include <unordered_map>
#include <vector>
using namespace std;

struct I { int x; I() : x(-1) {} operator int() { return x; } void operator=(int r) { x = r; } };

inline int parse_number(const char*& p) {
    int x = 0;
    while (isdigit(*p)) {
        x = x * 10 + (*p - '0');
        ++p;
    }
    return x > 0 ? x : 1;
}

inline void add_weight(vector<int>& s, int weight, int count = 1) {
    s.back() += weight * count;
}

int main() {
    char a[128], *p;
    int w;
    unordered_map<string, I> m;
    vector<int> v;
    
    while (scanf("%s", a), strcmp(a, "END_OF_FIRST_PART")) {
        scanf("%d", &w);
        m[string(a)] = v.size();
        v.push_back(w);
    }
    
    vector<int> s;
    while (scanf("%s", a), a[0] - '0') {
        s.clear();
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
                if (it == m.end() || it->second < 0) {
                    puts("UNKNOWN");
                    goto E;
                }
                int weight = v[it->second.x];
                int count = parse_number(p);
                add_weight(s, weight, count);
            } else if (*p == '(') {
                s.push_back(0);
                ++p;
            } else if (*p == ')') {
                ++p;
                int weight = s.back();
                s.pop_back();
                int count = parse_number(p);
                add_weight(s, weight, count);
            }
        }
        printf("%d\n", s[0]);
E:;
    }
    return 0;
}
