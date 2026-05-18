#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	int i = 1;
	int iTwo, iThree, iFive;
	iTwo = iThree = iFive = 0;
	while ( i <= 10000 ) /* i 從 1 遞增到 10000 */
	{
		if( i % 2 == 0 ) iTwo += i;   /* 是 2 的倍數, 執行累加 */ 
		if( i % 3 == 0 ) iThree += i; /* 是 3 的倍數, 執行累加 */ 
		if( i % 5 == 0 ) iFive += i;  /* 是 5 的倍數, 執行累加 */ 
		i++;
	}
	printf("1 到 10000 之間，所有 2 的倍數的總和是: %9d\n",iTwo);
	printf("1 到 10000 之間，所有 3 的倍數的總和是: %9d\n",iThree);
	printf("1 到 10000 之間，所有 5 的倍數的總和是: %9d\n",iFive);
	system("pause");
	return 0;
}
