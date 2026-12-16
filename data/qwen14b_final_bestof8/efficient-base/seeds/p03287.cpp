#include<stdio.h>
#include<map>
#define maxn 100005
using namespace std;
long long remainder[maxn];
long long a[maxn];
map<long long,long long>number_l;
int main()
{
    long long n,m,answer=0;
    scanf("%lld%lld",&n,&m);
    for(int i=1;i<=n;i++)
    {
        scanf("%lld",&a[i]);
        remainder[i]=remainder[i-1]+a[i];
        remainder[i]%=m;
        answer+=number_l[remainder[i]];
        number_l[remainder[i]]++;
    }
    answer+=number_l[0];/**自己为起点自己为终点没有算进去，要补上**/
    printf("%lld\n",answer);
    return 0;
}
