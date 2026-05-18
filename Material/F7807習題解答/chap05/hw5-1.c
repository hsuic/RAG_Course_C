#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	int a,b,c,min;
	printf("請輸入三個數: ");
	scanf("%d %d %d",&a,&b,&c);
	min = a < b ? a : b;
	min = min < c ? min : c ;
	printf("最小數為: %d\n",min);
    system("pause");
	return 0;
}