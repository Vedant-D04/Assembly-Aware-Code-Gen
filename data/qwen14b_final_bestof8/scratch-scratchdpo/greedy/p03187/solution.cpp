#include<cstdio>
int n,l,x[200005],ans;
int main(){
	scanf("%d%d",&l,&n);
	for(int i=0;i<n;i++)scanf("%d",x+i);
	x[n]=l;
	for(int i=0;i<n;i++){
		int d=x[i+1]-x[i];
		if(d>l-d)d=l-d;
		ans+=d;
	}
	printf("%d\n",ans);
	return 0;
}
