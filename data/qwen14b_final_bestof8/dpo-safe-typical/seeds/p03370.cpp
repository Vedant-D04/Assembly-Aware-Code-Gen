#include <bits/stdc++.h>
using namespace std;

template<typename T>
T get_value(std::istream& is);

int main() {
  cin.sync_with_stdio(false);
  cin.tie(nullptr);

  vector<int> needs(get_value<size_t>(cin));
  const auto source {get_value<int>(cin)};
  for (auto&e : needs)
    cin >> e;

  const auto left {source - accumulate(needs.begin(), needs.end(), 0)};
  cout << needs.size() + (left / *min_element(needs.begin(), needs.end())) << '\n';

  return 0;
}

template<typename T>
inline T get_value(std::istream& is)
{
  T v;
  is >> v;
  return v;
}
