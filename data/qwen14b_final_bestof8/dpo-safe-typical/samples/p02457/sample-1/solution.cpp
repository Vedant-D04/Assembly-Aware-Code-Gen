#include <bits/stdc++.h>
using namespace std;

int main(){
  ios::sync_with_stdio(false);
  cin.tie(0);
  
  unordered_set<int> S;
  vector<int> dump_buffer;
  int q;
  cin >> q;
  for (int i = 0; i < q; i++){
    int t;
    cin >> t;
    if (t == 0){
      int x;
      cin >> x;
      S.insert(x);
      cout << S.size() << '\n';
    }
    else if (t == 1){
      int x;
      cin >> x;
      cout << (S.count(x) ? 1 : 0) << '\n';
    }
    else if (t == 2){
      int x;
      cin >> x;
      S.erase(x);
    }
    else if (t == 3){
      int L, R;
      cin >> L >> R;
      dump_buffer.clear();
      for (const auto& elem : S){
        if (elem >= L && elem <= R){
          dump_buffer.push_back(elem);
        }
      }
      sort(dump_buffer.begin(), dump_buffer.end());
      for (const auto& elem : dump_buffer){
        cout << elem << '\n';
      }
    }
  }
}
