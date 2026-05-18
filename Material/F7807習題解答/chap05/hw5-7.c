#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	int ia,ib,ic;
	printf("請輸入三角形ABC的三邊長:\n");
	printf("AB邊長 = ");scanf("%d",&ia);
	printf("BC邊長 = ");scanf("%d",&ib);
	printf("CA邊長 = ");scanf("%d",&ic);
	if( ia + ib > ic ) {
		if( ia + ic > ib ) {
			if( ib + ic > ia ) {
				printf("所給的邊長可以成為三角形\n");
			}
			else {
				printf("不能成為三角形, 因為 %d + %d < %d\n",ib,ic,ia);
			}
		}
		else {
			printf("不能成為三角形, 因為 %d + %d < %d\n",ia,ic,ib);
		}
	}
	else {
		printf("不能成為三角形, 因為 %d + %d < %d\n",ia,ib,ic);
	}
	system("pause");
	return(0);
}
