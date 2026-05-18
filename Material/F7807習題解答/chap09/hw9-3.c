#include <stdio.h>
#include <stdlib.h>
 
typedef char STRING[10];

struct person{
	STRING cName;
	STRING cHometown;
	int iYear;
	char btype[3];
};
void GetInfo(struct person *); // 函式原型宣告, 傳指標型式
void PrintInfo(struct person *); // 函式原型宣告, 傳指標型式

int main(void){
	struct person info;
	GetInfo(&info);
	PrintInfo(&info);
	system("pause");
	return 0;
}
void GetInfo(struct person *infoGet){
	printf("  輸入姓名: ");
	scanf("%s",infoGet->cName);  // 輸入姓名
	printf("輸入出生地: ");
	scanf("%s",infoGet->cHometown); // 輸入出生地
	printf("輸入出生年: ");
	scanf("%d",&infoGet->iYear); // 輸入出生年
	printf("  輸入血型: ");
	scanf("%s",infoGet->btype); // 輸入血型
	printf("\n");
}
void PrintInfo(struct person *infoP){
    printf("  姓名: %s\n",infoP->cName);
	printf("出生地: %s\n",infoP->cHometown);
	printf("出生年: %d\n",infoP->iYear);
	printf("  血型: %s\n",infoP->btype);
}
