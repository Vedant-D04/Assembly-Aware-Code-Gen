#include <cstdio>
char a[105],b[105];
int main(){
	int n;
	scanf("%d",&n);
	while(n--){
		int lena=0,lenb=0;
		scanf("%s%s",a,b);
		while(a[lena]!='\0')lena++;
		while(b[lenb]!='\0')lenb++;
		if(lena>80||lenb>80){
			printf("overflow\n");
			continue;
		}
		int maxl=lena>lenb?lena:lenb;
		int sum[maxl+1]={0};
		int carry=0;
		for(int i=0;i<maxl;i++){
			sum[i]+=(i<lena?a[lena-1-i]-'0':0)+(i<lenb?b[lenb-1-i]-'0':0)+carry;
			carry=sum[i]/10;
			sum[i]%=10;
		}
		if(carry){
			maxl++;
			sum[maxl-1]=carry;
		}
		if(maxl>80){
			printf("overflow\n");
			continue;
		}
		for(int i=maxl-1;i>=0;i--){
			printf("%d",sum[i]);
		}
		printf("\n");
	}
	return 0;
}
