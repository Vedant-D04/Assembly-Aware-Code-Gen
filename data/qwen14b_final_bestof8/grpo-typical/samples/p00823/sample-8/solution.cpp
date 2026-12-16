#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

struct AtomInfo {
    int weight;
    int index;
};

inline int parseNumber(const char*& p) {
    int num = 0;
    while (isdigit(*p)) {
        num = num * 10 + (*p - '0');
        ++p;
    }
    return num;
}

int main() {
    char buffer[128];
    unordered_map<string, AtomInfo> atomMap;
    vector<int> weights;
    int weightIndex = 0;

    // Read atomic table
    while (true) {
        if (fgets(buffer, sizeof(buffer), stdin) == nullptr || strcmp(buffer, "END_OF_FIRST_PART\n") == 0) break;
        char* token = strtok(buffer, " \t");
        if (token != nullptr) {
            string symbol(token);
            token = strtok(nullptr, " \t");
            if (token != nullptr) {
                int weight = atoi(token);
                atomMap[symbol] = {weight, weightIndex};
                weights.push_back(weight);
                ++weightIndex;
            }
        }
    }

    // Process molecular formulas
    while (true) {
        if (fgets(buffer, sizeof(buffer), stdin) == nullptr || buffer[0] == '0') break;
        const char* p = buffer;
        int result = 0;
        vector<int> stack = {0};

        while (*p) {
            if (isupper(*p)) {
                string symbol(1, *p++);
                if (islower(*p)) {
                    symbol += *p++;
                }
                auto it = atomMap.find(symbol);
                if (it == atomMap.end()) {
                    printf("UNKNOWN\n");
                    goto next_formula;
                }
                int weight = weights[it->second.index];
                int count = isdigit(*p) ? parseNumber(p) : 1;
                stack.back() += weight * count;
            } else if (*p == '(') {
                stack.push_back(0);
                ++p;
            } else if (*p == ')') {
                ++p;
                int subWeight = stack.back();
                stack.pop_back();
                int count = isdigit(*p) ? parseNumber(p) : 1;
                stack.back() += subWeight * count;
            }
        }
        printf("%d\n", stack.front());
next_formula:;
    }
    return 0;
}
