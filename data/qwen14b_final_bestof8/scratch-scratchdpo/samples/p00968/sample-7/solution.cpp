#include <cstdio>
#include <cstring>

int main(){
	int n;
	scanf("%d",&n);
	char s[10];
	scanf("%s",s);
	while(n--){
		int flag=0;
		char s2[10];
		scanf("%s",s2);
		for(int i=0,j=0;s[i]&&s2[j];){
			if(s[i]>='0'&&s[i]<='9'){
				if(!(s2[j]>='0'&&s2[j]<='9')){
					flag=1;
					break;
				}
				int num1=0,num2=0;
				while(s[i]>='0'&&s[i]<='9')
					num1=num1*10+s[i++]-'0';
				while(s2[j]>='0'&&s2[j]<='9')
					num2=num2*10+s2[j++]-'0';
				if(num1!=num2){
					if(num1>num2)
						flag=1;
					else
						flag=-1;
					break;
				}
			}else{
				if(s2[j]>='0'&&s2[j]<='9'){
					flag=-1;
					break;
				}
				if(s[i]!=s2[j]){
					if(s[i]>s2[j])
						flag=1;
					else
						flag=-1;
					break;
				}
				i++;
				j++;
			}
		}
		if(!flag&&s[strlen(s2)]){
			flag=1;
		}
		if(flag==1)
			printf("-");
		else
			printf("+");
	}
	return 0;
}
