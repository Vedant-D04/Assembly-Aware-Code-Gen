#include <cstdio>
#include <cstdlib>
#include <cstring>

const int MAX_ATOMS = 100;
const int MAX_FORMULA_LENGTH = 80;

struct Atom {
    char symbol[3];
    int weight;
};

int main() {
    Atom atoms[MAX_ATOMS];
    int atom_count = 0;
    char formula[MAX_FORMULA_LENGTH + 1];

    // Read atomic table
    while (true) {
        if (scanf("%s", atoms[atom_count].symbol) != 1) break;
        if (strcmp(atoms[atom_count].symbol, "END_OF_FIRST_PART") == 0) break;
        scanf("%d", &atoms[atom_count].weight);
        ++atom_count;
    }

    // Read molecular formulas and calculate weights
    while (true) {
        if (scanf("%s", formula) != 1) break;
        if (formula[0] == '0') break;

        int stack[MAX_FORMULA_LENGTH / 2];
        int stack_top = 0;
        int current_weight = 0;
        int i = 0;

        while (formula[i] != '\0') {
            char c = formula[i];
            if (isupper(c)) {
                int len = 1;
                if (islower(formula[i + 1])) {
                    len = 2;
                    c = formula[i + 1];
                }
                bool found = false;
                for (int j = 0; j < atom_count; ++j) {
                    if (strncmp(atoms[j].symbol, &formula[i], len) == 0) {
                        int count = 1;
                        if (isdigit(formula[i + len])) {
                            count = 0;
                            while (isdigit(formula[i + len])) {
                                count = count * 10 + (formula[i + len] - '0');
                                ++len;
                            }
                        }
                        current_weight += atoms[j].weight * count;
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    printf("UNKNOWN\n");
                    goto next_formula;
                }
                i += len;
            } else if (c == '(') {
                stack[stack_top++] = current_weight;
                current_weight = 0;
                ++i;
            } else if (c == ')') {
                int repeat = 1;
                i++;
                if (isdigit(formula[i])) {
                    while (isdigit(formula[i])) {
                        repeat = repeat * 10 + (formula[i] - '0');
                        ++i;
                    }
                }
                current_weight *= repeat;
                current_weight += stack[--stack_top];
            }
        }
        printf("%d\n", current_weight);
next_formula:;
    }
    return 0;
}
