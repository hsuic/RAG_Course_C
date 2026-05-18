#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	int i = 1;
	int iThreeNF, iTwoThree;
	iThreeNF = iTwoThree = 0;
	while ( i <= 10000 ) /* i 眖 1 患糤 10000 */
	{
		if( (i % 3 == 0) && (i % 5 != 0) ) iThreeNF += i; /* 琌 3 籔ぃ琌 5 计, 磅︽仓 */  
		if( (i % 2 == 0 || i % 3 == 0 ) && (i % 6 != 0)) iTwoThree += i; /* 琌 2 ┪ 3 计, ぃ琌 6 计, 磅︽仓 */  
		i++;
	}
	printf("1  10000 ぇ丁琌 3 计ぃ琌 5 计羆㎝琌: %9d\n",iThreeNF);
	printf("1  10000 ぇ丁琌 2 ┪ 3 计ぃ琌 6 计羆㎝琌: %9d\n",iTwoThree);
	system("pause");
	return 0;
}
