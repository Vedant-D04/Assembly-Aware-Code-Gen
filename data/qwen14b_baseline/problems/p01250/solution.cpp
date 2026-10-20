#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

// Function to calculate the greatest common divisor
int gcd(int a, int b) {
    while (b != 0) {
        int temp = b;
        b = a % b;
        a = temp;
    }
    return a;
}

// Function to find the fraction that approximates pi within the given error
void findFraction(double error) {
    double pi = 3.14159265358979323846;
    int num = 3, den = 1;
    
    // Iterate over possible denominators
    for (int d = 2; d <= 1000000; ++d) {
        int n = static_cast<int>(pi * d + 0.5);
        double approx = static_cast<double>(n) / d;
        
        if (fabs(approx - pi) <= error) {
            int g = gcd(n, d);
            num = n / g;
            den = d / g;
            break;
        }
    }
    
    cout << num << "/" << den << endl;
}

int main() {
    double error;
    while (cin >> error) {
        if (error == 0.0) break;
        findFraction(error);
    }
    return 0;
}
