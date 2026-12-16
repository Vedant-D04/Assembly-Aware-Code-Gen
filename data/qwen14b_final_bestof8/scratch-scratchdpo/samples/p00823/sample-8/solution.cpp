#include <cstdio>
#include <cstring>
#include <cstdlib>
#define MAXN 85
#define MAXM 100005
int n,m;
struct node {
    char s[MAXN];
    int v;
} a[MAXN];

int find(char *s) {
    int i;
    for (i=1;i<=n;++i)
        if (!strcmp(s,a[i].s))
            return i;
    return -1;
}

void get(char *s) {
    int i,j,k,l,v;
    for (i=0,j=0,s[j]=0; i<strlen(s); ++i) {
        if (s[i]=='(')
            s[j++]='(',s[j++]=0;
        else if (s[i]==')')
            s[j++]=')',s[j++]=0;
        else if (s[i]>='0'&&s[i]<='9') {
            k=i+1;
            while (s[k]>='0'&&s[k]<='9') ++k;
            l=k-i;
            s[j++]='*';
            s[j++]=0;
            strncpy(s+j,s+i,l);
            s[j+l]=0;
            i+=l-1;
        }
        else {
            k=i+1;
            if (s[k]>='a'&&s[k]<='z') ++k;
            l=k-i;
            strncpy(s+j,s+i,l);
            s[j+l]=0;
            j+=l;
        }
    }
}

int main() {
    char s[MAXN],t[MAXN];
    int i,j,k,l,v,flag;
    while (gets(s)) {
        if (!strcmp(s,"END_OF_FIRST_PART"))
            break;
        sscanf(s,"%s%d",a[++n].s,&a[n].v);
    }
    while (gets(s)) {
        if (!strcmp(s,"0"))
            break;
        flag=1;
        get(s);
        m=0;
        for (i=0; i<strlen(s); ++i) {
            if (s[i]=='(')
                t[m++]=s[i];
            else if (s[i]==')') {
                j=m-1;
                while (t[j]!='(') --j;
                l=m-j-1;
                if (l==1) {
                    strcpy(t+j,t+j+1);
                    --m;
                }
                else {
                    t[m-l]=t[j];
                    for (k=j+1;k<m;++k)
                        t[k]=t[k+l];
                    m-=l;
                }
            }
            else if (s[i]=='*') {
                j=m-1;
                while (t[j]!='('&&t[j]!='*') --j;
                if (t[j]=='(')
                    t[++m]=t[j];
                else {
                    v=atoi(t+j+1);
                    strncpy(t+j+1,t+j,v);
                    t[m]=0;
                    m+=v-1;
                }
            }
        }
        if (flag)
            for (i=0; i<m; ++i) {
                k=find(&t[i]);
                if (k==-1) {
                    printf("UNKNOWN\n");
                    flag=0;
                    break;
                }
                v=a[k].v;
                while (i+1<m&&t[i+1]>='0'&&t[i+1]<='9') {
                    v*=t[i+1]-'0';
                    ++i;
                }
                j=i;
                while (j>=0&&t[j]!=')'&&t[j]!='*'&&t[j]!='(') --j;
                if (j>=0)
                    strncpy(&t[j+1],&t[i+1],m-i-1);
                t[m-(i-j)]=0;
                m-=i-j;
                i=j;
            }
        if (flag) {
            k=0;
            for (i=0; i<m; ++i) {
                j=find(&t[i]);
                if (j==-1)
                    break;
                v=a[j].v;
                while (i+1<m&&t[i+1]>='0'&&t[i+1]<='9') {
                    v*=t[i+1]-'0';
                    ++i;
                }
                k+=v;
            }
            if (j!=-1)
                printf("%d\n",k);
            else
                printf("UNKNOWN\n");
        }
    }
    return 0;
}
