#include<cstdio>
#include<cstring>
#define MAXN 205
char a[MAXN],b[MAXN];
int main(){
	int n;
	scanf("%d",&n);
	while(n--){
		scanf("%s%s",a,b);
		int lena=strlen(a),lenb=strlen(b);
		if(lena>80||lenb>80){
			printf("overflow\n");
			continue;
		}
		int ans[MAXN]={0},lena1=lena,lenb1=lenb;
		while(lena1&&lenb1){
			ans[lena1+lenb1-1]+=(a[lena1-1]-'0')+(b[lenb1-1]-'0');
			lena1--;
			lenb1--;
		}
		while(lena1){
			ans[lena1]+=a[lena1-1]-'0';
			lena1--;
		}
		while(lenb1){
			ans[lenb1]+=b[lenb1-1]-'0';
			lenb1--;
		}
		for(int i=MAXN-1;i>=1;i--){
			if(ans[i]>=10){
				ans[i-1]+=ans[i]/10;
				ans[i]%=10;
			}
		}
		int flag=0;
		for(int i=0;i<MAXN;i++){
			if(ans[i]!=0){
				flag=1;
			}
			if(flag==1){
				printf("%d",ans[i]);
			}
		}
		if(flag==0){
			printf("0");
		}
		printf("\n");
	}
	return 0;
}
