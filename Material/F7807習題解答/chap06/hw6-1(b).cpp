#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	int i; 
	int iSum_2=0;
	int iSum_3=0;
	int iSum_5=0;
	for(i=0;i<=1000;i++){
		if(i%2==0){
			iSum_2=iSum_2+i;
		}
		if(i%3==0){
			iSum_3=iSum_3+i;
		}
		if(i%5==0){
			iSum_5=iSum_5+i;
		}
	}
	printf("1到1000中所有2的倍數的和=%d\n",iSum_2);
	printf("1到1000中所有3的倍數的和=%d\n",iSum_3);
	printf("1到1000中所有5的倍數的和=%d\n",iSum_5);
	system("pause"); return(0);
}