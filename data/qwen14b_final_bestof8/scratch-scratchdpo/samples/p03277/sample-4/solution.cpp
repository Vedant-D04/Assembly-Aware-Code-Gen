#include <cstdio>
#include <algorithm>

#define MAXN (100000)
int n;
int a[MAXN];

int main(){
  scanf("%d",&n);
  for(int i=0;i<n;i++){
    scanf("%d",a+i);
  }
  std::sort(a,a+n);
  printf("%d\n",a[n*n/2]);
  return 0;
}
