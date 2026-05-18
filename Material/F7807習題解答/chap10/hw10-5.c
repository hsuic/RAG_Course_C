#include <stdio.h>
#include <stdlib.h>
struct StuInfo {
	int	 iID;
	char cName[10];
	char cBirthday[10];
};
int main(void)
{
	FILE *pfin, *pfout;	
	struct StuInfo stu[3];
	int i; //stu 的索引值
	if( (pfout = fopen("StudentInfo.bin","wb")) == NULL ) {  
		printf("StudentInfo.bin 檔案無法開啟");
		system("pause"); return(0); 
	}
	for( i = 0 ; i < 3 ; i++ ) {
		printf("輸入學號: ");
		scanf("%d",&stu[i].iID );
		printf("輸入姓名: ");
		scanf("%s",stu[i].cName );
		printf("輸入出生日期(YYMMDD): ");
		scanf("%s",stu[i].cBirthday );
	}
	for( i = 0 ; i < 3 ; i++ ) {
		fwrite(&stu[i].iID,	sizeof(int),  1, pfout); // 輸出學號
		fwrite(stu[i].cName, sizeof(char), 10, pfout); // 輸出姓名 
		fwrite(stu[i].cBirthday, sizeof(char), 10, pfout); // 輸出生日
	}
	
	fclose(pfout);

	if( (pfin = fopen("StudentInfo.bin","rb")) == NULL ) {  
		printf("StudentInfo.bin 檔案無法開啟");
		system("pause"); return(0); 
	}
	for( i = 0 ; i < 3 ; i++ ) {
		fread(&stu[i].iID,		sizeof(int),  1, pfout); // 讀取學號
		fread(&stu[i].cName,	sizeof(char), 10, pfout); // 讀取姓名 
		fread(&stu[i].cBirthday,sizeof(char), 10, pfout); // 讀取生日
		printf("%6d %9s %8s\n",stu[i].iID,stu[i].cName,stu[i].cBirthday);
	}

	fclose(pfin); system("pause"); return(0); // 關閉檔案
}