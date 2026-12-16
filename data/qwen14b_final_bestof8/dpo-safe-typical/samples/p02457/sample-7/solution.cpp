#include <bits/stdc++.h>
using namespace std;

unordered_set<int> S;

int main(){
  int q;
  cin >> q;
  while (q--) {
    int t;
    cin >> t;
    if (t == 0) { // Insert
      int x;
      cin >> x;
      S.insert(x);
      cout << S.size() << '\n';
    }
    else if (t == 1) { // Find
      int x;
      cin >> x;
      cout << (S.count(x) ? 1 : 0) << '\n';
    }
    else if (t == 2) { // Delete
      int x;
      cin >> x;
      S.erase(x);
    }
    else if (t == 3) { // Dump
      int L, R;
      cin >> L >> R;
      vector<int> temp;
      for (const auto& elem : S) {
        if (elem >= L && elem <= R) {
          temp.push_back(elem);
        }
      }
      sort(temp.begin(), temp.end());
      for (const auto& elem : temp) {
        cout << elem << '\n';
      }
    }
  }
}
