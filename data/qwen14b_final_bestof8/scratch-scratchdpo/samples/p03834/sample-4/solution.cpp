#include <cstdio>
int main()
{
	char str[20];
	scanf("%s",str);
	for(int i=0;i<19;++i)
		if(str[i]==',') str[i]=' ';
	printf("%s\n",str);
	return 0;
}
