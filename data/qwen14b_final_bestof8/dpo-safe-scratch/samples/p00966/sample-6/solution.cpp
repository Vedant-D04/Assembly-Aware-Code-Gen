#include <bits/stdc++.h>
using namespace std;

int main(){
    ios::sync_with_stdio(false);
    cin.tie(0);

    int n,a,b,q;
    cin >> n >> a >> b >> q;
    vector<char> s(n+1,'?');
    for(int i=0;i<a;i++){
        int idx;
        char c;
        cin >> idx >> c;
        s[idx] = c;
    }
    vector<pair<int,int>> hints(b);
    for(int i=0;i<b;i++){
        cin >> hints[i].first >> hints[i].second;
    }
    // build a segment tree to store the segments
    vector<vector<pair<int,int>>> seg_tree(4*n,vector<pair<int,int>>());
    auto update = [&](auto&& self,int node,int l,int r,int ql,int qr,pair<int,int> val)->void{
        if(l > r || ql > r || l > qr)return;
        if(ql <= l && r <= qr){
            seg_tree[node].push_back(val);
            return;
        }
        int m = (l+r)/2;
        self(self,node*2,l,m,ql,qr,val);
        self(self,node*2+1,m+1,r,ql,qr,val);
    };
    auto query = [&](auto&& self,int node,int l,int r,int ql,int qr)->vector<pair<int,int>>{
        if(l > r || ql > r || l > qr)return {};
        if(ql <= l && r <= qr){
            return seg_tree[node];
        }
        int m = (l+r)/2;
        auto left = self(self,node*2,l,m,ql,qr);
        auto right = self(self,node*2+1,m+1,r,ql,qr);
        left.insert(left.end(),right.begin(),right.end());
        return left;
    };
    for(auto& [y,h]:hints){
        update(update,1,1,n,y,n,{y-h,abs(y-h)});
    }
    // propagate the segments down
    auto propagate = [&](auto&& self,int node,int l,int r)->void{
        if(seg_tree[node].empty())return;
        if(l == r){
            for(auto& [y,h]:seg_tree[node]){
                s[l] = s[l+h];
            }
            seg_tree[node].clear();
            return;
        }
        int m = (l+r)/2;
        for(auto& [y,h]:seg_tree[node]){
            if(y <= m){
                update(update,1,1,n,y,m,{y-h,abs(y-h)});
            }else{
                update(update,1,1,n,y,n,{y-h,abs(y-h)});
            }
        }
        seg_tree[node].clear();
        self(self,node*2,l,m);
        self(self,node*2+1,m+1,r);
    };
    propagate(propagate,1,1,n);
    // answer the queries
    for(int i=0;i<q;i++){
        int z;
        cin >> z;
        cout << s[z];
    }
    cout << '\n';
}
