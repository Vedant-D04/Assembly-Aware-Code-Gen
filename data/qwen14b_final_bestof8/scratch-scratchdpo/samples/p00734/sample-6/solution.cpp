#include <cstdio>
int t[105],h[105];
int main(){
	int n,m;
	while(scanf("%d%d",&n,&m),n|m){
		int st=0,sh=0;
		for(int i=0;i<n;++i)scanf("%d",t+i),st+=t[i];
		for(int i=0;i<m;++i)scanf("%d",h+i),sh+=h[i];
		int d=(st-sh)>>1;
		if(d%2==1){puts("-1");continue;}
		d/=2;
		int res=1<<30;
		int ta=-1,tb=-1;
		for(int i=0;i<n;++i)
			for(int j=0;j<m;++j)
				if(t[i]-h[j]==d&&t[i]+h[j]<res)
					res=t[i]+h[j],ta=t[i],tb=h[j];
		if(ta<0)puts("-1");
		else printf("%d %d\n",ta,tb);
	}
	return 0;
}
