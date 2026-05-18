#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define SIZE 10
int main(void){
	int iNum[SIZE];
	int *pi;
	int i, j, itmp, iSwitch;

	srand(time(NULL));
	for(i = 0 ; i < SIZE ; i++) iNum[i] = rand()%999 + 1;
	pi = iNum;  //將指位器pi指向iNum開頭
	printf("原始數列: ");
	for( i = 0 ; i < SIZE ; i++) printf("%4d ",*(pi+i));
	printf("\n");
	do {
		iSwitch = 0;  // 假設沒有更換資料的位置
		for( i = 0 ; i < SIZE-1 ; i++ ) {
			if( *(pi+i) < *(pi+i+1) ) { // 後面數字比較大，資料交換
				itmp = *(pi+i);
				*(pi+i) = *(pi+i+1);
				*(pi+i+1) = itmp;
				iSwitch = 1;  // 資料交換了
			}
		}
	} while( iSwitch ) ;
	printf("排序結果: ");
	for( i = 0 ; i < SIZE ; i++) printf("%4d ",*(pi+i));
	printf("\n");
	system("pause");return(0);
}