#include <stdio.h>
#include <stdlib.h>
#define NUM 8
#define NUM2 4
void ScoreInput(int [][NUM2]);
void ScorePrint(int [][NUM2]);
void ScoreSorting(int, int [][NUM2]);
void ScoreInput(int iScore[NUM][NUM2]){
	int iChoice = 0, iTotal = 0;
	int i;
	do {
		printf("\n選擇 1:輸入座號 2:輸入國文成績 3:輸入數學成績 4:結束輸入\n");
		scanf("%d",&iChoice);
		fflush(stdin);
		if( iChoice == 1 ) {
			printf("請依序輸入8個座號，每個座號間請以空白間隔開\n");
			for( i=0;i<NUM;i++ )
				scanf("%d",&iScore[i][0]);
		}
		else if( iChoice == 2 ) {
			printf("請依序輸入8位學生的國文成績，每筆成績間請以空白間隔開\n");
			for( i=0;i<NUM;i++ )
				scanf("%d",&iScore[i][1]);
		}
		else if( iChoice == 3 ) {
			printf("請依序輸入8位學生的數學成績，每筆成績間請以空白間隔開\n");
			for( i=0;i<NUM;i++ )
				scanf("%d",&iScore[i][2]);
		}
		else if( iChoice == 4 ) printf("回到主選單\n");;
		fflush(stdin);
	} while( iChoice!=4 );

	for( i = 0; i < NUM; i++ ) iScore[i][3] = iScore[i][1] + iScore[i][2];
	printf("\n");
}
void ScorePrint(int iScore[][NUM2]){
	int i,j, iFlag = 1;
	int iChoice = 0;

	do {
		printf("要以哪個項目來進行排序： 1.座號 2.國文成績 3.數學成績 4.總成績\n");
		scanf("%d",&iChoice);
		if( iChoice >= 1 && iChoice <= 4 ) {
			ScoreSorting(iChoice, iScore);
			iFlag = 0; // 選擇成功
		}
		fflush(stdin);
	} while( iFlag ); // 沒有選對前，不斷的提出詢問
	printf("座號|國文成績|數學成績|總成績\n");
	for( i=0;i<NUM;i++ ){
		for( j=0;j<NUM2;j++ ) 
			printf("%4d	",iScore[i][j]);
		printf("\n");
	}
	fflush(stdin);
}
void ScoreSorting(int iChoice, int iScore[][NUM2]){
	int i, j;
	int iTmp;
	int max = 0,min = 0;

	switch(iChoice) {
		case 1:
			for( i = 0 ; i < NUM-1 ; i++ ){
				min = i;
				for( j = i + 1 ; j < NUM ; j++ )
					if( iScore[min][0] > iScore[j][0] ) min = j;
				iTmp = iScore[i][0]; iScore[i][0] = iScore[min][0]; iScore[min][0] = iTmp;
				iTmp = iScore[i][1]; iScore[i][1] = iScore[min][1]; iScore[min][1] = iTmp;
				iTmp = iScore[i][2]; iScore[i][2] = iScore[min][2]; iScore[min][2] = iTmp;
				iTmp = iScore[i][3]; iScore[i][3] = iScore[min][3]; iScore[min][3] = iTmp;
			}
			break;
		case 2:
		case 3:
		case 4:
			for( i = 0 ; i < NUM-1 ; i++ ){
				max = i;
				for( j = i + 1 ; j < NUM ; j++ )
					if( iScore[max][iChoice-1] < iScore[j][iChoice-1] ) max = j;
				iTmp = iScore[i][0]; iScore[i][0] = iScore[max][0]; iScore[max][0] = iTmp;
				iTmp = iScore[i][1]; iScore[i][1] = iScore[max][1]; iScore[max][1] = iTmp;
				iTmp = iScore[i][2]; iScore[i][2] = iScore[max][2]; iScore[max][2] = iTmp;
				iTmp = iScore[i][3]; iScore[i][3] = iScore[max][3]; iScore[max][3] = iTmp;
			}
		break;
	}
}
int main(void){
	int iChoice;
	int iScore[8][4] = {0};
	do {
		printf("選擇 1:輸入成績 2:輸出成績 3:結束執行\n");
		scanf("%d",&iChoice);
		fflush(stdin);
		if( iChoice == 1 ) ScoreInput(iScore);// 呼叫 ScoreInput函式
		else if( iChoice == 2 ) ScorePrint(iScore); // 呼叫 ScoreOutput 函式
		else if( iChoice == 3 ) printf("程式結束\n");;
	} while(iChoice != 3);
	system("pause"); return (0);
}