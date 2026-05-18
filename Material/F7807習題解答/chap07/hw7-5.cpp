#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define NUM 10		// 定義陣列大小的常數
void NumGen(int []);	// 原型宣告
void Sorting(int, int [], int);	// 原型宣告

void NumGen(int iNum[]) {
	int i;
	srand((unsigned)time(NULL)); // 設定亂數產生的起點, 執行一次即可
	for( i = 0 ; i < NUM ; i++ ) iNum[i] = 1+(int)(rand()%98+1);
}
void Sorting(int iDir, int iNum[], int n) {
	int i, j, iTemp;
	int max = 0, min = 0;
	
	if(iDir-1){
		for( i=0 ; i < n-1 ; i++ ){
			max = i;
			for( j = i+1 ; j < n ; j++ )
				if( iNum[max] < iNum[j] ) max = j;
			iTemp = iNum[i];
			iNum[i] = iNum[max];
			iNum[max] = iTemp;
		}
	}
	else{
		for( i = 0 ; i < n ; i++ ){
			min = i;
			for( j = i+1 ; j < n ; j++ )
				if( iNum[min] > iNum[j] ) min = j;
			iTemp = iNum[i];
			iNum[i] = iNum[min];
			iNum[min] = iTemp;
		}
	}
}
int main(void)
{
	int iDir, i;
	int iNum[NUM]={0};
	
	NumGen(iNum); // 呼叫函式，產生陣列 iNum 的內容
	printf("iNum陣列包含：");
	for( i=0 ; i<NUM; i++) printf("%3d",iNum[i]);
	printf("\n");

	printf("請選擇 : 1.由小大排列 2.由大到小排列\n");
	scanf("%d",&iDir);
	Sorting(iDir, iNum, NUM);
	printf("排序後結果：");
	for( i=0 ; i<NUM; i++) printf("%3d",iNum[i]);
	printf("\n");
	system("pause"); return(0);
}