#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

int main() {
    char a[128];
    int w, x, i;
    unordered_map<string, int> m;
    vector<int> v;
    
    // Read the atomic table
    while (scanf("%s", a), strcmp(a, "END_OF_FIRST_PART")) {
        scanf("%d", &w);
        m[string(a)] = v.size();
        v.push_back(w);
    }
    
    // Process each molecular formula
    while (scanf("%s", a), a[0] != '0') {
        vector<int> s;
        s.push_back(0);
        char *p = a;
        
        while (*p) {
            if (isupper(*p)) {
                string symbol;
                if (islower(p[1])) {
                    symbol = string(p, 2);
                    p += 2;
                } else {
                    symbol = string(p, 1);
                    ++p;
                }
                
                auto it = m.find(symbol);
                if (it == m.end()) {
                    puts("UNKNOWN");
                    goto E;
                }
                i = it->second;
                
                if (isdigit(*p)) {
                    x = strtol(p, &p, 10);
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
                    x = strtol(p, &p, 10);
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
