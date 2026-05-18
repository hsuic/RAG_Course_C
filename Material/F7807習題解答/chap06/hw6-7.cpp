#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int main(void)
{
	int A[10],B[10];
	int minA, minB; //紀錄i,j
	int i, j;
	srand((unsigned)time(NULL)); // 設定亂數產生的起點, 執行一次即可
	for(i=0;i<10;i++){
		A[i] = rand()%999+1;
		B[i] = rand()%999+1;
	}
	printf("陣列 A 的內容：");
	for( j = 0; j < 10 ; j++ ) printf("%4d",A[j]);
	printf("\n陣列 B 的內容：");
	for( j = 0; j < 10 ; j++ ) printf("%4d",B[j]);
	printf("\n");
	minA = minB = 0;
	for( i = 0; i < 10 ; i++ ) 
		for( j = 0; j < 10 ; j++ ){
			if( abs( A[i] - B[j] ) < abs(A[minA]-B[minB]) ) { //abs()即表示絕對值
				minA = i;  // 記下擁有最小值的 i, j
				minB = j;
			}
		}
	printf("abs(A[%d] - B[%d]) = abs(%4d - %4d) = %d 為最小值\n",minA,minB,A[minA],B[minB],abs(A[minA]-B[minB]));
	system("pause"); return(0);
}