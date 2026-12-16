#include <stdio.h>
#include <algorithm>
using namespace std;
int n,m,x,y,a,b;
char s[100000],t[100000];
int main(){
 scanf("%d%d%s%s",&n,&m,s,t);
 x=n/__gcd(n,m); y=m/__gcd(n,m);
 for(int i=0;i<x;i++){
  a=i*n/x;
  for(int j=0;j<y;j++)if(s[i]!=t[j*m/y])goto end;
 }
 for(int i=0;i<y;i++){
  b=i*m/y;
  for(int j=0;j<x;j++)if(t[i]!=s[j*n/x])goto end;
 }
 printf("%d",x*y);
 return 0;
end:
 puts("-1");
}
