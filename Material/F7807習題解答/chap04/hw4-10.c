#include <stdio.h>
#include <stdlib.h>
int Sum(int n)
{
	int ix = 1; 
	int iTotal = 0; /* 計算總和, 初始值為 0 */
	while( ix <= n ) /* ix 從 1 遞增到 n */
	{
		iTotal = iTotal + ix;
		ix++; /* ix = ix + 1 */
	}
	return(iTotal); /* 傳回加總的結果 */
}
int main(void)
{
	int iret, ix;
	printf("請輸入介於 10 到 50000 的數值: ");
	scanf("%d",&ix);
	while( ix >= 10 && ix <= 50000 )  /* ix 必須介於 10 到 50000 之間 */
	{
		iret = Sum(ix); /* 呼叫 Sum 函式，以 ix 為引數，也就是使用者輸入的數值 */
		printf("1+2+.....+%5d = %11d\n",ix,iret);
		fflush(stdin);
		printf("請輸入介於 10 到 50000 的數值: ");
		scanf("%d",&ix);
	}
	printf("輸入數值超過可接受的範圍, 停止執行\n");
	system("pause");
	return 0;
}
