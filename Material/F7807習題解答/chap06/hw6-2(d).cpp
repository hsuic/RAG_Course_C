#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	int n = 13;
	int i, a, j;
	for(i = 1; i <= n ; i += 2){ 
		if( i <= n/2 + 1 ) { // 上半部
			a = (n - i) / 2; // 前面需空出的空間
			for( j = 1 ; j <= a ; j++ ) printf(" ");
			if( i == 1 ) printf("*");
			else {
				printf("*");
				for( j = 1 ; j <= i-2; j++ ) printf(" ");
				printf("*");
			}
			printf("\n");	
		}
		else {  // 下半部
			for( j = 1 ; j <= (i-1)/2 ; j++ ) // 前面需空出的空間
				printf(" ");
			if( i == n ) printf("*");
			else {
				printf("*");
				for( j = 1 ; j <= (n-i)-1; j++ ) printf(" ");
				printf("*");
			}
			printf("\n");	
		}
	}
	system("pause"); return(0);
}