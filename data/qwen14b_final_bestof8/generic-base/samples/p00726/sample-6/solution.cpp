#include <iostream>
#include <string>
#include <stack>
#include <tuple>

using namespace std;

char find_char_at_position(const string& compressed, int position) {
    stack<tuple<int, string>> stk;
    int len = 0;
    
    for (int i = 0; i < compressed.size(); ++i) {
        if (isdigit(compressed[i])) {
            int num = 0;
            while (isdigit(compressed[i])) {
                num = num * 10 + (compressed[i] - '0');
                ++i;
            }
            --i;
            string seq;
            if (compressed[i + 1] == '(') {
                int balance = 1;
                for (int j = i + 2; j < compressed.size(); ++j) {
                    if (compressed[j] == '(') ++balance;
                    else if (compressed[j] == ')') --balance;
                    if (balance == 0) {
                        seq = compressed.substr(i + 2, j - i - 2);
                        break;
                    }
                }
                i = j;
            } else {
                seq = compressed.substr(i + 1, 1);
            }
            stk.emplace(num, seq);
        } else {
            stk.emplace(1, string(1, compressed[i]));
        }
    }
    
    while (!stk.empty()) {
        auto [num, seq] = stk.top();
        stk.pop();
        int seq_len = seq.size();
        if (len + num * seq_len > position) {
            return find_char_at_position(seq, position % seq_len);
        }
        len += num * seq_len;
    }
    
    return '0';
}

int main() {
    string s;
    int i;
    while (cin >> s >> i && !(s == "0" && i == 0)) {
        cout << find_char_at_position(s, i) << endl;
    }
    return 0;
}
