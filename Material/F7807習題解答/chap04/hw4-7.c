#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	int ix = 0; 
	int iFifty, iTen, iFive, iOne;
	printf("請輸入您的換幣金額: "); scanf("%d",&ix);
	while( ix >= 50 ) { /* 輸入的金額必須大於等於 50 */
		iFifty = ix/50;		/* 計算 50 圓硬幣的個數*/
		iTen  = (ix%50)/10;	/* 計算 10圓硬幣的個數*/
		iFive = (ix%10)/5;	/* 計算 5 圓硬幣的個數*/
		iOne = (ix%10)%5;	/* 計算 1 圓硬幣的個數*/
		printf("可兌換: 50 圓%3d 個\n        10 圓%3d 個\n",iFifty,iTen);
		printf("         5 圓%3d 個\n         1 圓%3d 個\n",iFive,iOne);
		fflush(stdin);
		printf("請輸入您的換幣金額: ");
		scanf("%d",&ix);
	}
	printf("您輸入的金額小於 50, 程式停止執行\n");
	system("pause");
	return 0;
}
