#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int main(void)
{
	char A[11],t; 
	int i, j, k;
	srand((unsigned)time(NULL)); // 設定亂數產生的起點, 執行一次即可
	for(i=0;i<10;i++)
		A[i] = rand()%57 + 65;
	A[10]='\0';
	printf("交換前:");
	for( j = 0; j < 11 ; j++ ) printf("%c ",A[j]);
	printf("\n");
	for( i = 1; i < 10 ; i++ ) {
		j = 0; t = A[i]; //保留目前讀取的數
		while( t > A[j] && j < i ) j++; // j 將指到應該插入的位置 
		if( j != i ) {  // 當插入的位置就是目前讀取的位置就無須執行搬移操作
			for( k = i ; k > j ; k--) A[k] = A[k-1]; // 每一個數都往後搬一格
			A[j] = t; // 將目前讀取的數插入指定的位置
		}
	}
	printf("交換後:");
	for( j = 0; j < 11; j++ ) printf("%c ",A[j]);
	printf("\n");
	system("pause"); return(0);
}