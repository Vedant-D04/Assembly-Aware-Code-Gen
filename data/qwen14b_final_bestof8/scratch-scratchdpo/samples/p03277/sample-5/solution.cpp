#include<cstdio>
int a[100005],b[200005];
int main(){
	int n,i,j,t,l,r,m=0;
	scanf("%d",&n);
	for(i=1;i<=n;i++)scanf("%d",&a[i]),b[i]=b[i+n]=a[i];
	for(l=1;l<=2*n-1;l++){
		t=0;
		for(r=l+1;r<=2*n;r++){
			b[r]=b[r]<b[r-1]?b[r]:b[r-1];
			if(++t>=n)t--;
			else if(t==n-1)b[m++]=b[r];
		}
	}
	printf("%d",b[(m+1)/2]);
	return 0;
}
