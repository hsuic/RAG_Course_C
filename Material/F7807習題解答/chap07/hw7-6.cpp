#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define NUM 10		// 定義陣列大小的常數

static int Sp = 0;

int Push(int, int []);
int Pop(int []);

int Push(int n, int iStack[]){
	if( Sp<10 ){
		iStack[Sp] = n;
		Sp++;
		return 1;
	}
	else return 0;
}
int Pop(int iStack[]){
	int iTemp = 0;

	if( Sp<=0 ) return 0;
	else{
		Sp-=1;
		iTemp = iStack[Sp];
		iStack[Sp] = 0;
		return iTemp;
	}
}
int main(void)
{
	int iDir = 1, i = 0, j;
	int iStack[NUM]={0};
	int iTemp;

	srand((unsigned)time(NULL)); // 設定亂數產生的起點, 執行一次即可
	
	while( i<20 ){		
		if(iDir){
			iTemp = 1+(int)(99*(float)rand()/RAND_MAX);
			printf("將 %3d 放入堆疊中    ",iTemp);
			if( Push(iTemp, iStack) ) {
				printf("堆疊中有: ");
				for( j = Sp-1; j >= 0 ; j-- ) printf("%3d ", iStack[j]);
				printf("\n");
			}		
			else printf("堆疊已經滿了\n");
		}
		else{
			iTemp = Pop(iStack);
			if( iTemp==0 ) printf("堆疊已經沒有資料\n");
			else printf("從堆疊取出 %3d\n",iTemp);
		}
		iDir = rand()%2;
		i++;
	}
	system("pause"); return(0);
}