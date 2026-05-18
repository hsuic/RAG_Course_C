#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	int n = 13;
	int i, a, j;
	for(i = 1; i <= n; i+= 2){
		a = (n - i) / 2; // 前面需空出的空間
		for( j = 1 ; j <= a ; j++ )
			printf(" ");
		if( i == 1 ) printf("*"); // 第一行只有一個 *
		else {
			for( j = 1 ; j <= i/2 ; j++ ) printf("*");
			printf(" "); // 中間的空白
			for( j = 1 ; j <= i/2 ; j++ ) printf("*");
		}
		printf("\n");	
	}
	system("pause"); return(0);
}