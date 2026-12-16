#include<iostream>

int main() {
    int a, b, c, d, e, k;
    int dist[5];
    std::cin >> a;
    std::cin >> b;
    std::cin >> c;
    std::cin >> d;
    std::cin >> e;
    std::cin >> k;

    dist[0] = a; dist[1] = b; dist[2] = c;
    dist[3] = d; dist[4] = e;

    for(int i=0; i<5; i++)
      for(int j=i+1; j<5; j++)
        if(dist[j] - dist[i] > k) {
          std::cout << ":(";
          return 0;
        }

    std::cout << "Yay!";
    return 0;
}
