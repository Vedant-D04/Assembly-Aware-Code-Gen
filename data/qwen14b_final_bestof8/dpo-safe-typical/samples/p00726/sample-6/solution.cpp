#include <iostream>
#include <string>
#include <vector>
using namespace std;

bool flag;

struct Token {
    char type; // 'L' for letter, 'N' for number, 'S' for start of sequence, 'E' for end of sequence
    int value; // used for numbers and letter values (A=0, B=1, ..., Z=25)
};

vector<Token> tokenize(const string& s) {
    vector<Token> tokens;
    for (int i = 0; i < s.size(); ++i) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            tokens.push_back({'L', s[i] - 'A'});
        } else if (s[i] >= '0' && s[i] <= '9') {
            int num = 0;
            while (s[i] >= '0' && s[i] <= '9') {
                num = num * 10 + (s[i] - '0');
                ++i;
            }
            --i;
            tokens.push_back({'N', num});
        } else if (s[i] == '(') {
            tokens.push_back({'S', 0});
        } else if (s[i] == ')') {
            tokens.push_back({'E', 0});
        }
    }
    return tokens;
}

long long solve(const vector<Token>& tokens, long long I, int pos = 0) {
    long long cnt = 0;
    while (!flag && pos < tokens.size()) {
        const Token& t = tokens[pos++];
        if (t.type == 'L') {
            cnt++;
            if (I == cnt) {
                cout << char(t.value + 'A') << '\n';
                flag = true;
            }
        } else if (t.type == 'N') {
            if (tokens[pos].type == 'L') {
                cnt += t.value;
                if (I <= cnt && !flag) {
                    cout << char(tokens[pos++].value + 'A') << '\n';
                    flag = true;
                }
            } else {
                int start = pos;
                int depth = 1;
                while (depth) {
                    if (tokens[pos].type == 'S') depth++;
                    else if (tokens[pos].type == 'E') depth--;
                    ++pos;
                }
                --pos;
                long long A = solve(tokens, I - cnt, start + 1);
                if (I <= cnt + A * t.value && !flag) {
                    solve(tokens, (I - cnt + A - 1) % A + 1, start + 1);
                }
                cnt += A * t.value;
            }
        }
    }
    return cnt;
}

int main() {
    string s;
    long long I;
    while (cin >> s >> I, s != "0") {
        flag = false;
        auto tokens = tokenize(s);
        solve(tokens, I + 1);
        if (!flag) cout << 0 << '\n';
    }
    return 0;
}
