#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	int n = 13;
	int i, a, j;
	for(i = 1; i <= n/2+1; i+= 2){ // 上半部
		a = (n - i) / 2; // 前面需空出的空間
		for( j = 1 ; j <= a ; j++ )
			printf(" ");
		for( j = 1 ; j <= i ; j++ )
			printf("*");
		printf("\n");	
	}
	for(i = n/2-1 ; i >= 1; i -= 2){  //下半部
		a = (n - i) / 2; // 前面需空出的空間
		for( j = 1 ; j <= a ; j++ )
			printf(" ");
		for( j = 1 ; j <= i ; j++ )
			printf("*");
		printf("\n");	
	}
	system("pause"); return(0);
}