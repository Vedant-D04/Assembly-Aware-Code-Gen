#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <cctype>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

unordered_map<string, int> atom_weights;
char buffer[81];

int parse_weight(char*& p, int default_weight = 1) {
    if (!isdigit(*p)) return default_weight;
    int weight = 0;
    while (isdigit(*p)) {
        weight = weight * 10 + (*p - '0');
        ++p;
    }
    return weight;
}

int parse_formula(char*& p) {
    vector<int> stack;
    stack.push_back(0);
    while (*p) {
        if (isupper(*p)) {
            string atom(1, *p++);
            if (islower(*p)) atom += *p++;
            auto it = atom_weights.find(atom);
            if (it == atom_weights.end()) return -1;
            int weight = it->second;
            int count = parse_weight(p);
            stack.back() += weight * count;
        } else if (*p == '(') {
            ++p;
            stack.push_back(0);
        } else if (*p == ')') {
            ++p;
            int weight = stack.back();
            stack.pop_back();
            int count = parse_weight(p);
            stack.back() += weight * count;
        }
    }
    return stack[0];
}

int main() {
    char a[128], *p, *q;
    int w;
    while (scanf("%s", a), strcmp(a, "END_OF_FIRST_PART")) {
        scanf("%d", &w);
        atom_weights[a] = w;
    }
    while (scanf("%80s", buffer) == 1 && buffer[0] != '0') {
        int weight = parse_formula(buffer);
        if (weight == -1) printf("UNKNOWN\n");
        else printf("%d\n", weight);
    }
    return 0;
}
