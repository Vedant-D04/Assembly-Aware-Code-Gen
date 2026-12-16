#include <stdio.h>

int main()
{
	int m, d;
	scanf("%d%d", &m, &d);
	
	int ans = 0;
	for(int i=2; i<=m; i++)
	{
		int tens = i / 10;
		int ones = i % 10;
		if(tens >= 2 && ones >= 2 && tens*ones <= d)
			ans++;
	}
	
	printf("%d\n", ans);
	return 0;
}
