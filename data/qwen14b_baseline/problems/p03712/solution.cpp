#include <iostream>
#include <vector>
using namespace std;

int main() {
    int H, W;
    cin >> H >> W;
    
    vector<string> image(H);
    for (int i = 0; i < H; ++i) {
        cin >> image[i];
    }
    
    // Print the top border
    for (int i = 0; i < W + 2; ++i) {
        cout << "#";
    }
    cout << endl;
    
    // Print the image with borders
    for (int i = 0; i < H; ++i) {
        cout << "#";
        cout << image[i];
        cout << "#" << endl;
    }
    
    // Print the bottom border
    for (int i = 0; i < W + 2; ++i) {
        cout << "#";
    }
    cout << endl;
    
    return 0;
}
