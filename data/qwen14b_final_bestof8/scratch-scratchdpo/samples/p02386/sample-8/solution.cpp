#include <cstdio>
using namespace std;

int n,a[100][6];

int main(){
	scanf("%d",&n);
	for(int i=0;i<n;i++){
		for(int j=0;j<6;j++)
			scanf("%d",&a[i][j]);
	}
	int ans=1;
	for(int i=0;i<n-1 && ans;i++)
		for(int j=i+1;j<n && ans;j++){
			ans=0;
			for(int k=0;k<6;k++)
				for(int l=0;l<6;l++)
					if(a[i][k]==a[j][l]){
						ans=1;
						break;
					}
			if(!ans) break;
		}
	printf("%s\n",ans?"No":"Yes");
	return 0;
}
