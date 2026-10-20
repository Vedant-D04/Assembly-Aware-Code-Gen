#include <iostream>
using namespace std;

int main() {
    int a, b;
    cin >> a >> b;

    // Calculate the height of the two towers
    int h1 = (a * (a + 1)) / 2;
    int h2 = (b * (b + 1)) / 2;

    // The difference in height between the two towers
    int height_diff = h2 - h1;

    // The depth of the snow cover is the difference in height minus the distance between the towers
    int snow_cover = height_diff - 1;

    cout << snow_cover << endl;

    return 0;
}
