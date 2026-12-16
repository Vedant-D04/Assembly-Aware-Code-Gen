#include <iostream>
#include <string>
#include <stack>
using namespace std;

string expand(const string &s) {
    stack<pair<int, int>> st;
    string res;
    for(int i = 0; i < s.size(); ++i) {
        if(isdigit(s[i])) {
            int num = s[i] - '0';
            while(i + 1 < s.size() && isdigit(s[i + 1])) {
                num = num * 10 + (s[++i] - '0');
            }
            st.push({num, res.size()});
        } else if(s[i] == ')') {
            int repeat = st.top().first;
            int start = st.top().second;
            st.pop();
            string sub = res.substr(start);
            while(--repeat) {
                res += sub;
            }
        } else {
            res += s[i];
        }
    }
    return res;
}

int main(){
    string s;
    int i;
    while(cin >> s >> i){
        if(s == "0" && i == 0) break;
        string expanded = expand(s);
        if(i >= expanded.size()){
            cout << "0\n";
        } else{
            cout << expanded[i] << "\n";
        }
    }
    return 0;
}
