#include <cstdio>
using namespace std;

int n, a[100][6];
bool mark[100];

int main(){
	scanf("%d", &n);
	for(int i=0;i<n;i++)
		for(int j=0;j<6;j++)
			scanf("%d", &a[i][j]);
	for(int i=0;i<n;i++){
		for(int j=0;j<n;j++){
			if(i!=j && !mark[j]){
				int cnt=0;
				for(int k=0;k<6;k++)
					for(int l=0;l<6;l++)
						if(a[i][k]==a[j][l])
							cnt++;
				if(cnt==6){
					mark[j]=true;
					break;
				}
			}
		}
	}
	bool f=true;
	for(int i=0;i<n;i++)
		f&=!mark[i];
	puts(f?"Yes":"No");
	return 0;
}
