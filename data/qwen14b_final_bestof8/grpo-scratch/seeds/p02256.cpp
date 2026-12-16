#include <iostream>
#include <stdio.h>
#include <algorithm>
#include <string>
#include <cmath>
#include<math.h>
using namespace std;

int main() {
	int x, y; cin >> x >> y;
	if (x < y)swap(x, y);
	while (y>0) {
		int r = x % y;
		x = y;
		y = r;
	}
	cout << x << '\n';
}
