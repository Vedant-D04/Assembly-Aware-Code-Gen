#include <iostream>
#include <algorithm>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int heights[10];
    for(int i = 0; i < 10; ++i){
        cin >> heights[i];
    }

    nth_element(heights, heights + 3, heights + 10, greater<int>());
    sort(heights, heights + 3, greater<int>());

    cout << heights[0] << '\n';
    cout << heights[1] << '\n';
    cout << heights[2] << '\n';

    return 0;
}
