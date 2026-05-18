#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int main(void)
{
	int A[10]; 
	int i, j, t;
	int iSwitch; // 綟计秈︽が传砞﹚
	srand((unsigned)time(NULL)); // 砞﹚睹计玻ネ癬翴, 磅︽Ω
	for(i = 0; i < 10 ; i++)
		A[i] = rand()%999 + 1;
	printf("ユ传玡:");
	for( j = 0; j < 10 ; j++ )
		printf("%4d",A[j]);
	printf("\n");
	do {
		iSwitch = 0; // 安砞綟计⊿Τが传
		for( i = 0 ; i < 9 ; i++ ) { // 浪跌玡 n-1 计
			if( A[i] > A[i+1] ) { // 抖岿粇,惠ユ传
				t = A[i]; A[i] = A[i+1]; A[i+1] = t; // 綟计が传
				iSwitch = 1; // 綟计Τが传
			}
		}	
	} while( iSwitch ); // 讽綟计Τユ传,ゲ斗秈︽Ω浪琩
	printf("ユ传:");
	for( j = 0; j < 10 ; j++ ) printf("%4d",A[j]); // 块ヘ玡逼挡狦
	printf("\n");
	system("pause"); return(0);
}
