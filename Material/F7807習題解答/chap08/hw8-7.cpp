#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int main(void)
{
	int iNum[5][4];
	int *piN[5][4];	//宣告二維指標陣列
	int i, j, k;	//i,j:外與內迴圈變數, k:目前排序的 column 編號
	int min;
	int *piTmp;
	srand((unsigned)time(NULL));
	for(i = 0; i < 5; i++) {
		for(j = 0; j < 4; j++)
			*(iNum[i]+j)= rand()%999+1;  //用亂數產生 1~999 的整數填滿 iNum 矩陣
	}
	for( i = 0; i < 5 ; i++)
		for( j = 0 ; j < 4 ; j++)
			piN[i][j] = iNum[i] + j;	//指定 iNum[i]+j 給 piN[i][j]

	printf("排序前\n");
	for( i = 0; i < 5 ; i++) {
		for( j = 0 ; j < 4 ; j++) {
			printf("%5d",*piN[i][j]);   //輸出排序過後iNum的完整內容
		}
		printf("\n");
	}
	// 以 iNum 的每一個 column 作為排序的對象進行排序,但只能變動 piN 的內容
	for( k = 0; k < 4; k++ ) {    // 四個column
		for( i = 0; i < 4 ; i++) {   // 選擇排序法
			min = i;
			for( j = i + 1 ; j < 5; j++) {
				 if( *piN[min][k] > *piN[j][k] )
					 min = j;
			}
			piTmp = piN[min][k];
			piN[min][k] = piN[i][k];
			piN[i][k] = piTmp;
		}
		// 每一個 column排序完，即輸出排序後的結果
		printf("Column %d 排序後\n",k+1);
		for( i = 0; i < 5 ; i++) {
			for( j = 0 ; j < 4 ; j++)
				printf("%5d",*piN[i][j] );   //輸出排序過後iNum的完整內容
			printf("\n");
		}
	}
    system("pause"); return(0);
}