#include <stdio.h>
#include <stdlib.h>

static int iCount = 0;

void Hanoi(int,int,int,int); //函式原型宣告
void Hanoi(int n,int s,int m,int d){	
	if ( n == 1 ){ // 終止條件
		iCount++;
		printf("將第%2d 個圓盤從塔%2d 搬到塔%2d\n",n,s,d);
		printf("這是第%2d 次搬動\n\n",iCount);
	}
	else {
		Hanoi(n-1,s,d,m); // 將上面的 n-1 個從塔 s 搬到塔 m
		iCount++;
		printf("將第%2d 個圓盤從塔%2d 搬到塔%2d\n",n,s,d);
		printf("這是第%2d 次搬動\n\n",iCount);
		Hanoi(n-1,m,s,d); // 將上面的 n-1 個從塔 m 搬到塔 d
	}
}

int main(void){
	int n;
	printf("有多少圓盤要搬: ");
	scanf("%d",&n);
	Hanoi(n,1,2,3);
	printf("%2d 個圓盤一共需要搬動%4d 次\n",n,iCount);
	system("pause"); return(0);
}