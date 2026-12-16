#include<cstdio>
#include<cstring>
using namespace std;
char s[15];
int main(){
	int n,i,j,len=0;
	scanf("%s",s);
	n=strlen(s);
	for(i=0;i<n;i++){
		for(j=i;j<n;j++){
			bool flag=true;
			for(int k=i;k<=j;k++){
				if(s[k]!='A'&&s[k]!='C'&&s[k]!='G'&&s[k]!='T'){
					flag=false;
					break;
				}
			}
			if(flag){
				len=max(len,j-i+1);
			}
		}
	}
	printf("%d\n",len);
	return 0;
}
