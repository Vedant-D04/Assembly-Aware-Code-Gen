#include <bits/stdc++.h>
using namespace std;

int main()
{
  string S;
  cin >> S;
  
  int hug = 0;
  int ssize = S.size();
  
  // Unroll the loop to handle more characters per iteration
  for (int i = 0; i < ssize / 2; i += 2) {
    if (i + 1 < ssize && S[i] != S[ssize - 1 - i]) {
      hug++;
    }
    if (S[i] != S[ssize - 1 - i]) {
      hug++;
    }
  }
  
  if (ssize % 2 == 1 && S[ssize / 2] != S[ssize / 2]) {
    hug++;
  }
  
  cout << hug << '\n';
}
