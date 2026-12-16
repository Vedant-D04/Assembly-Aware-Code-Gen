#include <cstdio>
#include <cctype>
#include <vector>

using namespace std;

char buffer[1000000];
int buffer_pos = 0;
int buffer_size = 0;

char read_char() {
    if (buffer_pos == buffer_size) {
        buffer_size = fread(buffer, 1, sizeof(buffer), stdin);
        buffer_pos = 0;
        if (buffer_size == 0) return EOF;
    }
    return buffer[buffer_pos++];
}

void unread_char(char ch) {
    buffer[--buffer_pos] = ch;
}

bool is_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

int read_number() {
    int num = 0;
    char ch = read_char();
    while (is_digit(ch)) {
        num = num * 10 + (ch - '0');
        ch = read_char();
    }
    unread_char(ch);
    return num;
}

int decompress(const char* str, int len, int& pos, int depth) {
    int repeat = 1;
    int start = pos;
    while (pos < len) {
        char ch = str[pos++];
        if (isupper(ch)) {
            if (pos - start > repeat) {
                repeat = pos - start;
            }
        } else if (ch == '(') {
            repeat *= decompress(str, len, pos, depth + 1);
        } else if (ch == ')') {
            break;
        }
    }
    return repeat;
}

int find_i_th_letter(const char* str, int len, int i) {
    int pos = 0;
    int repeat = 1;
    while (pos < len) {
        char ch = str[pos++];
        if (isupper(ch)) {
            repeat--;
            if (repeat < 0) {
                return ch;
            }
        } else if (ch == '(') {
            int inner_repeat = decompress(str, len, pos, 0);
            int inner_len = decompress(str, len, pos, 0);
            int inner_pos = find_i_th_letter(str + pos, len - pos, i);
            if (inner_pos != 0) {
                return inner_pos;
            }
            repeat -= inner_repeat;
            if (repeat < 0) {
                return find_i_th_letter(str + pos, len - pos, i + repeat * inner_len);
            }
            pos += inner_len;
        }
    }
    return 0;
}

int main() {
    char str[101];
    int i;
    while (true) {
        scanf("%s%d", str, &i);
        if (str[0] == '0' && i == 0) break;
        int len = strlen(str);
        int result = find_i_th_letter(str, len, i);
        printf("%c\n", result ? result : '0');
    }
    return 0;
}
