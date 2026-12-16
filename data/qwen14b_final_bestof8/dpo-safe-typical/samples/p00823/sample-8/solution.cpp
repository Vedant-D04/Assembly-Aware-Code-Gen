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
    
    // Read the atomic table
    while (scanf("%s", a), strcmp(a, "END_OF_FIRST_PART")) {
        int w;
        scanf("%d", &w);
        m[a] = v.size();
        v.push_back(w);
    }

    // Process each molecular formula
    while (scanf("%s", a), a[0] != '0') {
        int total_weight = 0;
        int stack[80];
        int top = 0;
        stack[top++] = 0;

        for (char *p = a; *p;) {
            if (isupper(*p)) {
                string atom;
                atom += *p++;
                if (islower(*p)) atom += *p++;
                auto it = m.find(atom);
                if (it == m.end()) {
                    printf("UNKNOWN\n");
                    goto next_formula;
                }
                int weight = v[it->second];
                int count = 1;
                if (isdigit(*p)) {
                    count = 0;
                    while (isdigit(*p)) {
                        count = count * 10 + (*p - '0');
                        p++;
                    }
                }
                stack[top - 1] += weight * count;
            } else if (*p == '(') {
                stack[top++] = 0;
                p++;
            } else if (*p == ')') {
                int sub_weight = stack[--top];
                p++;
                int repeat = 1;
                if (isdigit(*p)) {
                    repeat = 0;
                    while (isdigit(*p)) {
                        repeat = repeat * 10 + (*p - '0');
                        p++;
                    }
                }
                stack[top - 1] += sub_weight * repeat;
            }
        }
        printf("%d\n", stack[0]);

next_formula:;
    }

    return 0;
}
