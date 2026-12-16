#include<cstdio>
int n,m,l,r,ans,a[100010],c[10];
char x;
main(){
	while(scanf("%d",&n),n!=42){
		l=0;r=n-1;ans=0;
		for(m=1;m<=9;m++)c[m]=0;
		for(;l<=r;l++,r--)a[l]=m=a[r]=n;
		while(l<r){
			while(a[l]==c[a[l+1]])l++;
			while(a[r]==c[a[r-1]])r--;
			if(a[l]==a[r]||a[l+1]==a[r])ans++;
			else if(a[l+1]!=a[r+1]){
				ans++;l++;r--;
			}
			else{
				c[a[l+1]]=a[l];c[a[r]]=a[r-1];l++;r--;
			}
		}
		printf("%d\n",ans);
	}
}
