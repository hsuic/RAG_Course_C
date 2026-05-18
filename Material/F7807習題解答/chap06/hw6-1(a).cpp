#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	int i; 
	int iSum=0;
	for(i=3;i<=999;i+=3){
		iSum=iSum+i;
	}
	printf("3+6+9+12+15+....+999=%d\n",iSum);
	system("pause"); return(0);
}