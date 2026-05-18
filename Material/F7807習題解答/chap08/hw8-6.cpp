#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	int i,j;
	int A[3][3]={0},B[3][3]={0},C[3][3]={0};
	int *piA;
	piA = &A[0][0]; // piA 指向陣列 A 的開頭
	for( i = 0; i < 3 ; i++ ) {
		*(piA+i*3+i) = 1;	//等同於 piA[i][i] = 1;
		*(*(B+i)+i) = 1;	//等同於 B[i][i] = 1;
		*(C[i]+i) = 1;		//等同於 C[i][i] = 1;
	}
	// 輸出 A  B  C 三個陣列的內容
	printf("陣列 A 的內容\n");
	for( i = 0 ; i < 3 ; i++ ) {
		for( j = 0 ; j < 3 ; j++ ) 	printf("%3d",*(piA+i*3+j));
		printf("\n");
	}
	printf("陣列 B 的內容\n");
	for( i = 0 ; i < 3 ; i++ ) {
		for( j = 0 ; j < 3 ; j++ ) 	printf("%3d",*(*(B+i)+j));
		printf("\n");
	}
	printf("陣列 C 的內容\n");
	for( i = 0 ; i < 3 ; i++ ) {
		for( j = 0 ; j < 3 ; j++ ) 	printf("%3d",*(C[i]+j));
		printf("\n");
	}
	system("pause"); return(0);
}