#include <cstdio>
#include <cstring>

int n;
char s[1000][10];

bool cmp(int x,int y){
    int len1=strlen(s[x]),len2=strlen(s[y]);
    for(int i=0,j=0;i<len1||j<len2;){
        if(i==len1)return true;
        if(j==len2)return false;
        char c1=s[x][i],c2=s[y][j];
        if(c1>='0'&&c1<='9'){
            if(c2>='0'&&c2<='9'){
                int num1=0,num2=0;
                while(i<len1&&s[x][i]>='0'&&s[x][i]<='9')
                    num1=num1*10+s[x][i++]-'0';
                while(j<len2&&s[y][j]>='0'&&s[y][j]<='9')
                    num2=num2*10+s[y][j++]-'0';
                if(num1<num2)return true;
                if(num1>num2)return false;
            }else{
                return true;
            }
        }else{
            if(c2>='0'&&c2<='9'){
                return false;
            }else{
                if(c1<c2)return true;
                if(c1>c2)return false;
                i++;
                j++;
            }
        }
    }
    return true;
}

int main(){
    scanf("%d",&n);
    for(int i=0;i<=n;i++){
        scanf("%s",s[i]);
    }
    for(int i=1;i<=n;i++){
        puts(cmp(i,0)?"-":"+");
    }
}
