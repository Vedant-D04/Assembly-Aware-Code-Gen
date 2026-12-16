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

int main() {
    char a[128];
    unordered_map<string, I> m;
    vector<int> v;
    while (scanf("%s", a), strcmp(a, "END_OF_FIRST_PART")) {
        int w;
        scanf("%d", &w);
        m[string(a)] = v.size();
        v.push_back(w);
    }

    vector<int> stack;
    while (scanf("%s", a), a[0] != '0') {
        stack.clear();
        stack.push_back(0);
        const char* p = a;
        while (*p) {
            if (isupper(*p)) {
                int i;
                if (islower(p[1])) {
                    i = m[string(p, 2)];
                    p += 2;
                } else {
                    i = m[string(p, 1)];
                    ++p;
                }
                if (i < 0) {
                    puts("UNKNOWN");
                    goto E;
                }
                int x = 1;
                if (isdigit(*p)) {
                    char* q;
                    x = strtol(p, &q, 10);
                    p = q;
                }
                stack.back() += x * v[i];
            } else if (*p == '(') {
                stack.push_back(0);
                ++p;
            } else if (*p == ')') {
                ++p;
                int w = stack.back();
                stack.pop_back();
                int x = 1;
                if (isdigit(*p)) {
                    char* q;
                    x = strtol(p, &q, 10);
                    p = q;
                }
                stack.back() += w * x;
            }
        }
        printf("%d\n", stack[0]);
E:;
    }
    return 0;
}
