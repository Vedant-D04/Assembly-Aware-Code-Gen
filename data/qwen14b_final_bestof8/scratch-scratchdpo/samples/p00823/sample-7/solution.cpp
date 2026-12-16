#include<cstdio>
#include<cstring>
using namespace std;
int a[200],b[200];
char c[100];
int main(){
	while(gets(c)){
		if(strcmp(c,"END_OF_FIRST_PART")==0) break;
		int i=0,j=strlen(c)-1;
		while(c[i]==' ') i++;
		while(c[j]==' ') j--;
		char cc[10];
		int k=0;
		while(i<=j){
			cc[k++]=c[i++];
			if(c[i]<'A'||c[i]>'Z'){
				cc[k]=0;k=0;
				a[(int)cc[0]]=atoi(c+i);
				while(c[i]>='0'&&c[i]<='9') i++;
			}
		}
	}
	while(gets(c)){
		if(atoi(c)==0) break;
		int i=0,n=1,l=0;
		long long ans=0;
		while(c[i]){
			if(c[i]=='('){
				i++;
				n*=atoi(c+i);
			}
			else if(c[i]==')'){
				while(c[i+1]>='0'&&c[i+1]<='9') i++;
				n/=atoi(c+i+1);
				i+=atoi(c+i+1)+1;
			}
			else{
				int k=i;
				while(c[k]>='a'&&c[k]<='z') k++;
				b[l++]=atoi(c+k);
				while(c[k]>='0'&&c[k]<='9') k++;
				if(a[(int)c[i]]==0){puts("UNKNOWN");goto END;}
				ans+=n*a[(int)c[i]];
				i=k;
			}
		}
		printf("%lld\n",ans);
		END:;
	}
	return 0;
}
