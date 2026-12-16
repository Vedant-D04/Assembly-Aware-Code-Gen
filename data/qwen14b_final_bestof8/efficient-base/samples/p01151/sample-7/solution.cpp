#include <bits/stdc++.h>
using namespace std;

typedef long long ll;

bool dfs(int idx, int sum, vector<int>& cards, vector<int>& order) {
    if (idx == cards.size()) {
        return true;
    }
    for (int i = 0; i < cards.size(); ++i) {
        if (cards[i] != 0 && (sum % cards[i] == 0)) {
            order.push_back(cards[i]);
            int temp = cards[i];
            cards[i] = 0;
            if (dfs(idx + 1, sum + temp, cards, order)) {
                return true;
            }
            cards[i] = temp;
            order.pop_back();
        }
    }
    return false;
}

int main(){
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int n;
    while(cin >> n && n != 0){
        vector<int> cards(n);
        for(int &x : cards){
            cin >> x;
        }
        
        vector<int> order;
        if(dfs(0, 0, cards, order)){
            for(int i = 0; i < n; ++i){
                if(i) cout << ' ';
                cout << order[i];
            }
            cout << '\n';
        }else{
            cout << "No\n";
        }
    }
}
