#include <bits/stdc++.h>
using namespace std;

typedef long long ll;
const int MAXN = 1001;
const char UNK = '?';

vector<char> ans;
vector<pair<int, int>> sub;
vector<int> p;
vector<int> lcp;
string s;

void build_lcp() {
    int n = s.size();
    vector<int> rank(n);
    vector<int> tmp(n);
    for (int i = 0; i < n; ++i)
        rank[p[i]] = i;
    lcp.resize(n);
    int k = 0;
    for (int i = 0; i < n; ++i) {
        if (rank[i] == n - 1) {
            k = 0;
            continue;
        }
        int j = p[rank[i] + 1];
        while (i + k < n && j + k < n && s[i + k] == s[j + k]) ++k;
        lcp[rank[i]] = k;
        if (k > 0) --k;
    }
}

void build_suffix_array() {
    int n = s.size();
    p.resize(n);
    iota(p.begin(), p.end(), 0);
    stable_sort(p.begin(), p.end(), [&](int i, int j){ return s[i] < s[j]; });
    vector<int> c(n);
    c[p[0]] = 0;
    int classes = 1;
    for (int i = 1; i < n; ++i) {
        if (s[p[i]] != s[p[i - 1]]) ++classes;
        c[p[i]] = classes - 1;
    }
    vector<int> pn(n);
    vector<int> cn(n);
    for (int h = 1; h < n; h *= 2) {
        for (int i = 0; i < n; ++i) {
            pn[i] = p[i] - h;
            if (pn[i] < 0) pn[i] += n;
        }
        fill(cn.begin(), cn.end(), 0);
        for (int i = 0; i < n; ++i) ++cn[c[pn[i]]];
        for (int i = 1; i < classes; ++i) cn[i] += cn[i - 1];
        for (int i = n - 1; i >= 0; --i) p[--cn[c[pn[i]]]] = pn[i];
        cn[p[0]] = 0;
        classes = 1;
        for (int i = 1; i < n; ++i) {
            if (c[p[i]] != c[p[i - 1]] || c[(p[i] + h) % n] != c[(p[i - 1] + h) % n]) ++classes;
            cn[p[i]] = classes - 1;
        }
        swap(c, cn);
    }
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int n,a,b,q;
    cin >> n >> a >> b >> q;
    s = string(n,UNK);
    for(int i=0;i<a;++i){
        int pos;
        char ch;
        cin >> pos >> ch;
        --pos;
        s[pos] = ch;
    }
    for(int i=0;i<b;++i){
        int y,h;
        cin >> y >> h;
        sub.push_back({y,h});
    }
    for(int i=0;i<q;++i){
        int z;
        cin >> z;
        ans.push_back(z);
    }
    // Build suffix array and LCP array
    build_suffix_array();
    build_lcp();
    // Process substring equality hints
    for(auto &p:sub){
        int y=p.first,h=p.second;
        if(h==0)continue;
        for(int i=0;i<n;++i){
            if(p[i]==y){
                int len = y-(h+i);
                if(len<=0)break;
                int j=i+1;
                bool ok=true;
                while(j<n&&j-i<len){
                    if(s[p[j]]!=s[p[h+j-i]]){ok=false;break;}
                    ++j;
                }
                if(ok){
                    for(int k=0;k<len;++k)s[p[i+k]]=s[p[h+k]];
                }
            }
        }
    }
    // Answer the queries
    for(int i=0;i<q;++i){
        cout << s[ans[i]-1];
    }
    cout << "\n";
}
