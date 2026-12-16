#include<cstdio>
int n,p[10001],c;
int main(){
	while(~scanf("%d",&n)){
		c=0;
		for(int i=2;i<=n;++i){
			p[i]=1;
			for(int j=2;j*j<=i;++j)
				if(i%j==0){
					p[i]=0;
					break;
				}
		}
		for(int i=2;i<=n/2+1;++i)
			c+=p[i]*p[n+1-i];
		printf("%d\n",c);
	}
	return 0;
}
