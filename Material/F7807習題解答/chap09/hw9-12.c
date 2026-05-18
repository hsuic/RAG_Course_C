#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct Lotto{
	int iNumber;
	int iValue;  
} LUCKY;

int main(void){
	LUCKY luckyBall[42], lyTmp;
	int i, j, k, x, iMax;
	srand((unsigned)time(NULL));
	do{
		printf("執行幾次?(介於 10000 ~ 100000 間) \n");
		scanf("%d",&x);
	} while ( x < 10000 || x > 100000 );

	for( i = 0 ; i < 42 ; i++){
		luckyBall[i].iValue=0;
		luckyBall[i].iNumber=i+1;
	}

	for( i = 0 ; i < x ; i++){
		k = rand()%42;
		luckyBall[k].iValue++;
	}
	for(i = 0 ; i < 41 ; i++) {
		iMax = i;
		for(j = i+1 ; j < 42 ; j++) {
			if (luckyBall[j].iValue > luckyBall[iMax].iValue) iMax = j;
		}
		// 交換 luckyBall[i] 與 luckyBall[iMax] 的內容
		lyTmp = luckyBall[i];
		luckyBall[i] = luckyBall[iMax];
		luckyBall[iMax] = lyTmp ;
	}
	printf("當期號碼:");
	for( i = 0 ; i < 7; i++) printf(" %d ",luckyBall[i].iNumber);
	printf("\n");
	system("pause");return(0);
}