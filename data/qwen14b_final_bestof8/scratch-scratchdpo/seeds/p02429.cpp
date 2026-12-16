#include <algorithm>
#include<iostream>
#include<vector>
#include<deque>
#include<queue>
#include<list>
#include<stack>
#include<map>
#include<set>
#include<string>
#include <sstream>
#include<bitset>

#include<stdlib.h>
#include<string.h>
#include<math.h>
#include<limits.h>

using namespace std;


int main(){
  long ii,jj,kk,n,k,e;
  vector<int> a;
  bitset<32> m;
  bitset<32> t;
  bitset<32> tmp;
  int b[32];
  cin >> n;

  cin >> k;

  memset(b,0,sizeof(b));

  for(ii=0;ii<k;ii++){
    cin >> e;
    t.set(e);
    b[ii] = e;
  }
  
  int cnt;
  for(ii=0;ii<pow(2,k);ii++){
    cnt = 0;
    tmp = ii;

    for(jj=0;jj<k;jj++){
      if(tmp.test(jj)){
        //cout << "b[]" << jj << endl;
        cnt += pow(2,b[jj]);
      }
    }
    cout << cnt << ":" ;

    for(jj=0;jj<k;jj++){
      if(tmp.test(jj)){
        cout << " " << b[jj] ;
      }
    }

    cout << endl;
  }
  //for(ii=0;ii<pow(2,n);ii++){
  //  m = ii;
  //
  //  tmp = ~m  | t;
  //
  //  //cout << tmp << endl;
  //                        
  //  //cout << "ii:" << ii << endl;
  //  //cout << m << endl;
  //  //cout << t << endl;
  //  if(tmp.all()){
  //    cout << ii << ":";
  //
  //    for(jj=0;jj<n;jj++){
  //      if(m.test(jj)){
  //        cout << " " << jj;
  //      }
  //    }
  //  
  //    cout << endl;
  //  }
  //  
  //}

  
  return 0;
}

