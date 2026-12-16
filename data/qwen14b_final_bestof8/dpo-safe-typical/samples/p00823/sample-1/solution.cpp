#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <string>
using namespace std;

const int MAX_ATOMS = 128;
int atomicWeights[MAX_ATOMS];
bool isAtomicSymbol[MAX_ATOMS];
char atomicSymbols[MAX_ATOMS][3];

int getAtomicIndex(const char *symbol) {
    for (int i = 0; i < MAX_ATOMS; ++i) {
        if (strcmp(atomicSymbols[i], symbol) == 0) {
            return i;
        }
    }
    return -1;
}

int main() {
    char line[100];
    int weight, index;
    
    // Read atomic table
    while (fgets(line, sizeof(line), stdin)) {
        if (strcmp(line, "END OF FIRST PART\n") == 0) break;
        sscanf(line, "%s %d", atomicSymbols[index], &weight);
        atomicWeights[index] = weight;
        isAtomicSymbol[index] = true;
        index++;
    }

    // Process molecular formulas
    while (fgets(line, sizeof(line), stdin)) {
        if (line[0] == '0') break;
        
        int stack[100];
        int top = 0;
        stack[top++] = 0;
        
        for (char *p = line; *p; ) {
            if (isupper(*p)) {
                char symbol[3];
                symbol[0] = *p++; symbol[1] = 0;
                if (islower(*p)) symbol[1] = *p++, symbol[2] = 0;
                
                int idx = getAtomicIndex(symbol);
                if (idx == -1 || !isAtomicSymbol[idx]) {
                    printf("UNKNOWN\n");
                    goto next_formula;
                }
                
                int count = 1;
                if (isdigit(*p)) count = strtoul(p, &p, 10);
                
                stack[top - 1] += count * atomicWeights[idx];
            } else if (*p == '(') {
                stack[top++] = 0;
                p++;
            } else if (*p == ')') {
                p++;
                int val = stack[--top];
                int count = 1;
                if (isdigit(*p)) count = strtoul(p, &p, 10);
                
                stack[top - 1] += val * count;
            }
        }
        
        printf("%d\n", stack[0]);
next_formula:;
    }
    
    return 0;
}
