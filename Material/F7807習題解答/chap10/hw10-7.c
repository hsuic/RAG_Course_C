#include <stdio.h>
#include <stdlib.h>
typedef struct ItemList {
	char cName[10];
	int	 iPrice;
	int  iQuantity;
	int  iTotal;
}  ITEMLIST;
int main(void)
{
	FILE *pfile;	// 宣告指向檔案的結構指標
	ITEMLIST item[5];
	char cItemName[10]={'\0'}, cPrice[10]={'\0'}, cQuantity[10]={'\0'};
	int i;
	int iTotal=0;	// 計算總價
	if( (pfile = fopen("itemlist.txt","r")) == NULL ) {  // 判斷檔案是否開啟失敗
		printf("itemlist.txt 檔案無法開啟"); system("pause"); return(0); 
	}
	// 讀入標頭
	fscanf(pfile,"%s %s %s",cItemName, cPrice, cQuantity);
	printf("%-8s %-6s %-6s %-6s\n",cItemName, cPrice, cQuantity,"總價");
	for( i = 0 ; i < 5 ; i++ ) {
		fscanf(pfile,"%s %d %d",item[i].cName, &item[i].iPrice, &item[i].iQuantity);
		item[i].iTotal = item[i].iPrice * item[i].iQuantity;
		iTotal += item[i].iTotal;
		printf("%-8s %-6d %-6d %-6d\n",item[i].cName, item[i].iPrice, item[i].iQuantity, item[i].iTotal);
	}
	printf("%27d\n",iTotal);

	fclose(pfile); // 關閉檔案
	system("pause"); return(0);
}