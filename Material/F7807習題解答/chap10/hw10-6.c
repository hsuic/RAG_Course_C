#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int main(void)
{
	FILE *pfile;
	char cName[20]={'\0'}, cTel[20]={'\0'}, cBuf[200]={'\0'};
	int  iSex=1, iNum=0, iMints=0, iDays=0;
	if((pfile=fopen("message.txt","r+"))==NULL) { 
		printf("message.txt 檔案無法開啟");
		system("pause"); return(0); 
	} //開啟更新的檔案
	while( !feof(pfile) ) { // 顯示檔案的內容
		fgets(cBuf,80,pfile);
		printf("%s",cBuf);
	}
	rewind(pfile); //讀寫頭回到檔案頭
	printf("\n\n輸入訂位者的姓: "); gets(cName); fflush(stdin);
	printf("\n定位是(1)先生還是(2)小姐: "); scanf("%d",&iSex);
	if( strlen(cName) == 2 ) { // 一個中文字兩個字元
		if( iSex == 1 ) strcpy(&cName[2], "先生  "); // 保留後面的兩個空白
		else strcpy(&cName[2], "小姐  "); // 保留後面的兩個空白
	}
	else {
		if( iSex == 1 ) strcpy(&cName[4], "先生");
		else strcpy(&cName[4], "小姐");
	}
	printf("\n輸入訂位人數:"); scanf("%d",&iNum); fflush(stdin);
	printf("\n輸入提早到達時間:"); scanf("%d",&iMints); fflush(stdin);
	printf("\n輸入可取消的天數:"); scanf("%d",&iDays); fflush(stdin);
	printf("\n輸入電話:"); gets(cTel); 

	// 讀寫頭目前在開始的位置,寫入定位者頭銜
	fputs(cName,pfile);
	fseek(pfile,16,SEEK_CUR); // 移動到定位人數前
	fprintf(pfile,"%2d",iNum);
	fseek(pfile,20,SEEK_CUR); // 移動到分鐘前
	fprintf(pfile,"%2d",iMints);
	fseek(pfile,34,SEEK_CUR); // 移動取消日前
	fprintf(pfile,"%2d",iDays);
	fseek(pfile,22,SEEK_CUR); // 移動電話號碼前
	fputs(cTel,pfile);

	rewind(pfile); //讀寫頭回到檔案頭
	while( !feof(pfile) ) { // 顯示檔案的內容
		fgets(cBuf,80,pfile);
		printf("%s",cBuf);
	}
	printf("\n");
	fclose(pfile); system("pause"); return(0); // 關閉檔案
}