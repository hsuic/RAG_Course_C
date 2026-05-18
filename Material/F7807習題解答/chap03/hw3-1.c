#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	unsigned int ix;
	printf("請輸入一個十進位數: ");
	scanf("%ud\n",&ix);
	printf("10進位        8 進位        16 進位\n");
	printf("------------------------------------------\n");
	printf("%-14d%-#14o%#-14x\n",ix,ix,ix);
	system("pause");
	return(0);
}
