#include <stdio.h>
#include <stdlib.h>
typedef struct StuScores {
	char  cName[10];
	int	  iChi;
	int   iEng;
	int	  iMat;
	int   iTotal;
	float fAve;
}  STUSCORES;
int main(void)
{
	FILE *pfin, *pfout;	// 宣告指向檔案的結構指標
	STUSCORES stu[5];
	int i;
	if( (pfin = fopen("score.txt","r")) == NULL ) {  // 判斷檔案是否開啟失敗
		printf("score.txt 檔案無法開啟"); system("pause"); return(0); 
	}
	if( (pfout = fopen("result.txt","w")) == NULL ) {  // 判斷檔案是否開啟失敗
		printf("result.txt 檔案無法開啟"); system("pause"); return(0); 
	}
	fprintf(pfout," Name   Chi   Eng  Math   TOT  Ave\n");
	for( i = 0 ; i < 5 ; i++ ) {
		fscanf(pfin,"%s %d %d %d",stu[i].cName, &stu[i].iChi, &stu[i].iEng, &stu[i].iMat);
		stu[i].iTotal = stu[i].iChi + stu[i].iEng + stu[i].iMat;
		stu[i].fAve = stu[i].iTotal/3.0f;
		fprintf(pfout,"%5s %5d %5d %5d %5d %6.2f\n",stu[i].cName, stu[i].iChi, stu[i].iEng, stu[i].iMat, stu[i].iTotal, stu[i].fAve);
	}
	fclose(pfin); fclose(pfout); // 關閉檔案
	system("pause"); return(0);
}