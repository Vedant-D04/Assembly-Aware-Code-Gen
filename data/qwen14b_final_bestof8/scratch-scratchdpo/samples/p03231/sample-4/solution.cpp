#include <stdio.h>
#include <string.h>
#define rep(i,n) for (int i=0;i<n;i++)
#define MAX 100005

int n,m;
char s[MAX],t[MAX];
int l,r,k;

int main(){
  scanf("%d%d%s%s",&n,&m,s,t);
  l=n*m/__gcd(n,m);
  if (l>n*strlen(t)) printf("-1\n");
  else {
    k=l/n;
    r=k*strlen(s);
    rep(j,r){
      if (s[j%k]!=t[j/k]) {printf("-1\n");return 0;}
    }
    printf("%d\n",l);
  }
}
