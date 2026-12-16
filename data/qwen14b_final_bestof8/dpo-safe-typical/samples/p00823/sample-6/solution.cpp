#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

int main() {
    char a[128], *p;
    int w, x, i;
    unordered_map<string, int> m;
    vector<int> v;
    
    while (scanf("%s", a), strcmp(a, "END_OF_FIRST_PART")) {
        scanf("%d", &w);
        string s(a);
        m[s] = v.size();
        v.push_back(w);
    }

    while (scanf("%s", a), a[0] != '0') {
        int weight = 0;
        int stack[100];
        int top = 0;
        stack[top++] = 0;

        for (p = a; *p;) {
            if (isupper(*p)) {
                if (islower(p[1])) {
                    i = m[string(p, 2)];
                    p += 2;
                } else {
                    i = m[string(p, 1)];
                    ++p;
                }
                if (i == 0) {
                    printf("UNKNOWN\n");
                    goto E;
                }
                x = 1;
                while (isdigit(*p)) {
                    x = x * 10 + (*p - '0');
                    ++p;
                }
                stack[top - 1] += x * v[i - 1];
            } else if (*p == '(') {
                stack[top++] = 0;
                ++p;
            } else if (*p == ')') {
                ++p;
                int w = stack[--top];
                x = 1;
                while (isdigit(*p)) {
                    x = x * 10 + (*p - '0');
                    ++p;
                }
                stack[top - 1] += w * x;
            }
        }
        printf("%d\n", stack[0]);
    E:;
    }
    return 0;
}
