    #include <bits/stdc++.h>
    using namespace std;
     
	int price,hour,kotei;


    int main() {
      cin >> price >> hour >> kotei;
      
      if(price * hour <= kotei) {
        cout << price * hour << '\n';
      }
      else if (price * hour == kotei) {
        cout << kotei << '\n';
      }
      else {
        cout << kotei << '\n';
      }  
    }