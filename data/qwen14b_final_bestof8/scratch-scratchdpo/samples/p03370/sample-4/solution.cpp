#include<cstdio>
int n,m,t,a[105];
int main(){
	scanf("%d%d",&n,&m);
	for(int i=0;i<n;i++){
		scanf("%d",&a[i]);
		m-=a[i];
	}
	t=m;
	for(int i=0;i<n;i++){
		t/=a[i];
	}
	printf("%d\n",t+n);
	return 0;
}
