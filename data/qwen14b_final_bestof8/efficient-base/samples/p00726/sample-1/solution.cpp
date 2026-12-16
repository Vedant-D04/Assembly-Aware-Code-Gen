#include <cstdio>
#include <cstring>

const int MAXN = 105;
char s[MAXN];
int i;

int parse_number(int &pos) {
    int num = 0;
    while (s[pos] >= '0' && s[pos] <= '9') {
        num = num * 10 + s[pos] - '0';
        pos++;
    }
    return num;
}

int find_position(int pos, int target) {
    if (pos == strlen(s)) return -1;
    if (s[pos] >= 'A' && s[pos] <= 'Z') {
        if (target == 0) return pos;
        return find_position(pos + 1, target - 1);
    }
    if (s[pos] == '(') {
        int num = parse_number(++pos);
        int start = pos;
        int depth = 1;
        while (depth > 0) {
            if (s[pos] == '(') depth++;
            else if (s[pos] == ')') depth--;
            pos++;
        }
        int len = pos - start - 1;
        int repeat = num;
        int new_target = target;
        if (new_target < repeat * len) {
            new_target %= len;
            return find_position(start, new_target);
        } else if (new_target == repeat * len) {
            return pos - 1;
        } else {
            new_target -= repeat * len;
            return find_position(pos, new_target);
        }
    }
    return -1;
}

int main() {
    while (true) {
        scanf("%s%d", s, &i);
        if (s[0] == '0' && i == 0) break;
        int result = find_position(0, i);
        if (result == -1 || result >= strlen(s)) printf("0\n");
        else printf("%c\n", s[result]);
    }
    return 0;
}
