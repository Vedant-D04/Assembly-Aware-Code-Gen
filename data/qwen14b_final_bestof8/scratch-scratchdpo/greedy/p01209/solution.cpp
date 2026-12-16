#include<cstdio>
int n,m,a[13],b[13];
int main(){
	while(scanf("%d %s",&n,a+1),a[1]!=48||a[2]!=48){
		for(int i=1;i<=12&&a[i];i++)
			if(a[i]>97)a[i]-=32;
			b[i]=a[i]-48;
		int ans=0;
		for(int i=2;;i++){
			int t=0;
			for(int j=1;j<=12&&b[j];j++){
				t+=b[j]*10;
				b[j]=t/i;
				t%=i;
			}
			if(!b[1])break;
			for(int j=12;j&&!b[j];j--)b[j]=0;
			ans+=b[1];
		}
		printf("%d\n",ans);
	}
	return 0;
}
