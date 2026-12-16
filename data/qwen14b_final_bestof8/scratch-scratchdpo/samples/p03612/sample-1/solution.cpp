#include<cstdio>
using namespace std;
int n,a[100005],ans=0;
bool v[100005];
int main(){
scanf("%d",&n);
for(int i=1;i<=n;i++)scanf("%d",&a[i]);
for(int i=1;i<=n;i++){
if(v[i]||a[i]==i)continue;
int j=i;
while(a[j]!=i){
v[j]=1;
j=a[j];
}
ans+=j-i;
}
printf("%d",ans);
return 0;
}
