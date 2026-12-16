#include<cstdio>
#include<cstring>
#include<algorithm>
using namespace std;
const int maxn=1000005,maxm=200005;
int n,m,a[maxn],c[maxn],ans[maxn];
int lowbit(int x){
	return x&(-x);
}
void update(int x,int k){
	for(int i=x;i<=maxn;i+=lowbit(i))
		c[i]+=k;
}
int sum(int x){
	int s=0;
	for(int i=x;i;i-=lowbit(i))
		s+=c[i];
	return s;
}
int main(){
	scanf("%d",&n);
	int tot=0;
	for(int i=1;i<=n;i++){
		int op,x,L,R;
		scanf("%d%d",&op,&x);
		if(op==0){
			if(sum(x+1)-sum(x)==0){
				update(x+1,1);
				tot++;
				printf("%d\n",tot);
			}
		}
		else if(op==1){
			printf("%d\n",sum(x+1)-sum(x));
		}
		else if(op==2){
			if(sum(x+1)-sum(x)>0){
				update(x+1,-1);
				tot--;
			}
		}
		else{
			L=x;R=y;
			for(int j=L;j<=R;j++)
				if(sum(j+1)-sum(j)>0)
					printf("%d\n",j);
		}
	}
	return 0;
}
