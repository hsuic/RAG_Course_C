#include <stdio.h>
#include <stdlib.h>
#include <time.h>
int main(void)
{
	int A[10]; 
	int i, j, min, t;
	srand((unsigned)time(NULL)); // 砞﹚睹计玻ネ癬翴, 磅︽Ω
	for(i = 0; i < 10 ; i++) 
		A[i] = rand()%999+1;
	printf("ユ传玡:");
	for( j = 0; j < 10 ; j++ ) printf("%4d",A[j]);
	printf("\n");
	for( i = 0 ; i < 9 ; i++ ) {
		min = i; /*安砞ヘ玡程计琌A[min] */
		for( j = i+1 ; j < 10 ; j++ ) 
			if(A[min] > A[j]) min = j;
		t = A[min]; A[min] = A[i]; A[i] = t;  // 戈ユ传
	}
	printf("ユ传:");
	for( j = 0; j < 10; j++ ) 
		printf("%4d",A[j]);
	printf("\n");
	system("pause"); return(0);
}