#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <string_view>
#include <unordered_map>
#include <vector>

using namespace std;

int main() {
    char buffer[128];
    unordered_map<string_view, int> atom_weights;
    vector<int> stack;
    
    // Read atomic table
    while (true) {
        scanf("%s", buffer);
        if (strcmp(buffer, "END_OF_FIRST_PART") == 0) break;
        int weight;
        scanf("%d", &weight);
        atom_weights[string_view(buffer)] = weight;
    }
    
    // Process molecular formulas
    while (true) {
        scanf("%s", buffer);
        if (buffer[0] == '0') break;
        
        stack.clear();
        stack.push_back(0);
        char *p = buffer;
        
        while (*p) {
            if (isupper(*p)) {
                string_view symbol;
                if (islower(*(p + 1))) {
                    symbol = string_view(p, 2);
                    p += 2;
                } else {
                    symbol = string_view(p, 1);
                    ++p;
                }
                
                auto it = atom_weights.find(symbol);
                if (it == atom_weights.end()) {
                    printf("UNKNOWN\n");
                    goto next_formula;
                }
                
                int count = 1;
                if (isdigit(*p)) {
                    count = strtol(p, &p, 10);
                }
                stack.back() += count * it->second;
            } else if (*p == '(') {
                stack.push_back(0);
                ++p;
            } else if (*p == ')') {
                ++p;
                int weight = stack.back();
                stack.pop_back();
                int count = 1;
                if (isdigit(*p)) {
                    count = strtol(p, &p, 10);
                }
                stack.back() += weight * count;
            }
        }
        printf("%d\n", stack[0]);
next_formula:;
    }
    
    return 0;
}
