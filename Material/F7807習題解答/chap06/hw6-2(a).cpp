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
		for( j = 1 ; j <= i ; j++ )
			printf("*");			
		printf("\n");	
	}
	system("pause"); return(0);
}