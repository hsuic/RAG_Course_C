#include <stdio.h>
#include <stdlib.h>

#define SIZE 30

void Fib(int, int[]); // Fibonacci 數列函式的原型宣告
void Fib(int n, int Ary[]){ // Fibonacci 數列函式的定義
	int i;
	for( i = 0 ;i < n ; i++ ){
		if (i < 2) Ary[i] = 1;
		else Ary[i] = Ary[i - 1] + Ary[i - 2];
	}
}

int main(void){
	int i;
	int iFib[30]={0};

	Fib(SIZE, iFib);
	for(i = 0 ; i < SIZE ; i++ )
		printf("數列的第%3d 項為 %6d\n",(i + 1), iFib[i]);
	
	system("pause"); return(0);
}