#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	int i = 0;
	unsigned long lx = 1;
	unsigned long lTotal = 0;
	while ( i <= 30 )   /* i 從 1 遞增到 30 */ 
	{
		printf("        2^%2d = %10u\n",i,lx);
		lTotal = lTotal + lx; /* 加總 lx 到 iTotal 中*/
		lx = lx << 1; /*讓 lx 內容每次乘上 2 */
		i++;
	}
	printf("1+2+...+2^30 = %10u\n",lTotal);
	system("pause");
	return 0;
}
