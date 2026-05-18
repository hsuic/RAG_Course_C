#include <stdio.h>
#include <stdlib.h>

int main(void)
{
	int A, B, C, D;
	int max, min;
	printf("叫块钵俱计:\n");
	printf("A = "); scanf("%d",&A);
	printf("B = "); scanf("%d",&B);
	printf("C = "); scanf("%d",&C);
	printf("D = "); scanf("%d",&D);
	if( A > B ) { 
		if( C > D ) { 
			/* 眖 A C いт程 */
			if( A > C ) max = A; /* A 程 */
			else max = C; /* C 程 */
			/* 眖 B D いт程 */
			if( B > D ) min = D; /* D 程 */
			else min = B; /* B 程 */
		}
		else { /* D > C */
			/* 眖 A D いт程 */
			if( A > D ) max = A; /* A 程 */
			else max = D; /* D 程 */
			/* 眖 B C いт程 */
			if( B > C ) min = C; /* C 程 */
			else min = B; /* B 程 */
		}
	}
	else { /* B > A */ 
		if( C > D ) {
			/* 眖 B C いт程 */
			if( B > C ) max = B; /* B 程 */
			else max = C; /* C 程 */
			/* 眖 A D いт程 */
			if( A > D ) min = D; /* D 程 */
			else min = A; /* A 程 */
		}
		else { /* D > C */
			/* 眖 B D いт程 */
			if( B > D ) max = B; /* B 程 */
			else max = D; /* D 程 */
			/* 眖 A C いт程 */
			if( A > C ) min = C; /* C 程 */
			else min = A; /* A 程 */
		}
	}
	printf("max = %d min = %d",max,min);
    system("pause");
	return 0;
}