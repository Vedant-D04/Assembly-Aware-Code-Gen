#include <iostream>
#include <string>
#include <vector>
#include <array>

using namespace std;

typedef long long ll;
typedef array<int, 26> alphs;

const ll big = 2e18 + 10;

struct Node {
    ll len;
    alphs freq;
    Node* next;
};

Node* nodes[100001];

ll extend(string& s, int n) {
    int i = 0;
    while (i < n && s[i] == s[n - i - 1]) i++;
    return i * 2;
}

alphs solve(Node* node, ll pos) {
    alphs ans;
    if (pos == 0) return ans;
    if (node->len >= pos) {
        for (int j = 0; j < 26; j++) {
            ans[j] = node->freq[j] * (pos / node->len);
        }
        for (int j = 0; j < pos % node->len; j++) {
            ans[s[j] - 'a']++;
        }
    } else {
        ans = solve(node->next, pos);
        alphs tmp = solve(nodes[pos - node->len], node->len);
        for (int j = 0; j < 26; j++) {
            ans[j] += tmp[j];
        }
    }
    return ans;
}

int main() {
    string s;
    cin >> s;
    int n = s.size();
    ll l, r;
    cin >> l >> r;

    alphs initialFreq;
    for (char c : s) {
        initialFreq[c - 'a']++;
    }

    nodes[0] = new Node{extend(s, n), initialFreq, nullptr};
    for (int i = 1; ; i++) {
        nodes[i] = new Node{extend(s, i * n), alphs(), nodes[i - 1]};
        if (nodes[i]->len == i * n) break;
        alphs tmp = solve(nodes[i - 1], nodes[i]->len);
        for (int j = 0; j < 26; j++) {
            nodes[i]->freq[j] = tmp[j];
        }
    }

    alphs result = solve(nodes[nodes[n].next->next->next->next->next->next->next->next->next], r);
    alphs left = solve(nodes[nodes[n].next->next->next->next->next->next->next->next->next], l - 1);

    for (int i = 0; i < 26; i++) {
        result[i] -= left[i];
        cout << result[i] << " ";
    }

    return 0;
}
