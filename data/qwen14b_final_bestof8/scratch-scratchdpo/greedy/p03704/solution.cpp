#include<cstdio>
int main(){
	int d;
	scanf("%d",&d);
	int ans=0;
	for(int i=1;i<=9;i++){
		int x=i;
		for(int j=0;j<9;j++){
			if(x+d<1000000000){
				int y=x+d;
				int z=y;
				int w=0;
				while(z){
					w=w*10+z%10;
					z/=10;
				}
				if(w==x)
					ans++;
			}
			x=x*10+i;
		}
	}
	printf("%d\n",ans);
	return 0;
}
