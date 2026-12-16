#include <cstdio>
int n=0;
char s[105];
int main(){
    while(scanf("%s%d",s,&n)!=EOF){
        if(n==0&&s[0]=='0') break;
        int len=strlen(s);
        int cnt=0;
        int pos=0;
        int rep=0;
        bool flag=false;
        while(pos<len){
            if(isdigit(s[pos])){
                rep=rep*10+s[pos]-'0';
                pos++;
            }else if(s[pos]=='('){
                cnt++;
                rep=1;
                pos++;
            }else if(s[pos]==')'){
                cnt--;
                pos++;
            }else{
                for(int i=0;i<rep;i++){
                    if(cnt==0){
                        if(i+flag==n){
                            printf("%c\n",s[pos]);
                            flag=true;
                        }
                    }
                }
                rep=1;
                pos++;
            }
        }
        if(!flag) printf("0\n");
    }
    return 0;
}
