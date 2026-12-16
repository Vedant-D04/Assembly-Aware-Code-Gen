#include<cstdio>
int a[1000];
main(){
	int i,j,n,s=0,t;
	scanf("%d",&n);
	for(i=0;i<n;i++)scanf("%d",a+i);
	for(i=0;i<n;i++){
		t=a[i];
		j=i;
		for(int k=i+1;k<n;k++)
			if(a[k]<t)t=a[k],j=k;
		s+=a[j];
		a[j]=a[i];
	}
	printf("%d\n",s);
}
