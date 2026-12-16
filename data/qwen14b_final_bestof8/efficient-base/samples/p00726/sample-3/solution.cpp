#include <iostream>
#include <string>
#include <vector>
#include <cctype>

using namespace std;

struct Node {
    int repeat;
    string content;
};

vector<Node> parse(const string &s) {
    vector<Node> nodes;
    int n = s.size();
    for (int i = 0; i < n;) {
        if (isdigit(s[i])) {
            int j = i;
            while (j < n && isdigit(s[j])) ++j;
            int repeat = stoi(s.substr(i, j - i));
            i = j + 1;
            int open = 1, start = i;
            while (open > 0) {
                if (s[i] == '(') ++open;
                else if (s[i] == ')') --open;
                ++i;
            }
            nodes.push_back({repeat, s.substr(start, i - start - 1)});
        } else {
            nodes.push_back({1, string(1, s[i])});
            ++i;
        }
    }
    return nodes;
}

char getChar(const string &s, int i) {
    vector<Node> nodes = parse(s);
    for (const auto &node : nodes) {
        if (i >= node.repeat * node.content.size()) {
            i -= node.repeat * node.content.size();
        } else {
            int pos = i / node.repeat;
            return node.content[pos];
        }
    }
    return '0';
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string s;
    int i;
    while (cin >> s >> i) {
        if (s == "0" && i == 0) break;
        cout << getChar(s, i) << '\n';
    }

    return 0;
}
