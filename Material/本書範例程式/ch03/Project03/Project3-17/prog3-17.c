#define _CRT_SECURE_NO_WARNINGS // use microsoft visual studio need to declare this define, and  need to declare in first line of this file
#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	char cAsk1[20] = "輸入你的姓名:";
	char cAsk2[20] = "輸入你的學號:";
	char cName[20];
	char cId[20];
	char ch;
	printf("%s", cAsk1);
	scanf("%s", cName); // 輸入姓名
	//fflush(stdin); 在microsoft visual studio 沒功用
	//ch = getchar(); //add getchar() to read enter char
    puts(cAsk2);
	//gets(cId);	// 輸入學號
	scanf(" %s", cId); //解決: 在%s錢多一個空白格, 就會忽略掉前一個scanf所輸入的enter
	printf("你的姓名: %s 學號: %s\n", cName, cId);
	printf("%s", cAsk1);
	scanf("%s", cName); //瞭解字串的儲存內容
	system("pause");
	return(0);
}