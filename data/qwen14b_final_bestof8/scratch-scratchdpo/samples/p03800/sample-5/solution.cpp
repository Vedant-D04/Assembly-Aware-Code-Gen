#include<cstdio>
char c[100005];
int main(){
	int n;
	scanf("%d%s",&n,c+1);
	int f=0;
	for(int i=1;i<=n;++i){
		if(c[i]==c[i+1]){
			if(c[i]=='o'){
				if(!f){
					f=1;
					for(int j=1;j<=n;++j) putchar('S');
					return 0;
				}
				else{
					if(f==2){
						puts("-1");
						return 0;
					}
				}
			}
			else{
				if(!f){
					f=2;
					for(int j=1;j<=n;++j) putchar('W');
					return 0;
				}
				else{
					if(f==1){
						puts("-1");
						return 0;
					}
				}
			}
		}
		else{
			if(c[i]=='o'){
				if(!f){
					f=1;
					for(int j=1;j<=n;++j) putchar(j%2?'W':'S');
					return 0;
				}
				else{
					if(f!=1){
						puts("-1");
						return 0;
					}
				}
			}
			else{
				if(!f){
					f=2;
					for(int j=1;j<=n;++j) putchar(j%2?'S':'W');
					return 0;
				}
				else{
					if(f!=2){
						puts("-1");
						return 0;
					}
				}
			}
		}
	}
	return 0;
}
