#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct StuInfo{
	char cName[10];
	int iChi,iEng,iMat;
	float fAve;
};

void SortByAve(struct StuInfo []);
void SortByName(struct StuInfo *[]);

int main(void){
	struct StuInfo stu[5]={ "John"  ,83,73,67,0,
							"Mary"  ,87,93,79,0,
							"Brown" ,77,87,83,0,
							"Frank" ,88,74,91,0,
							"Alison",62,71,81,0
	};
	struct StuInfo *pStu[5];

	int i;
	for( i = 0 ; i < 5; i++){
		stu[i].fAve=(stu[i].iChi+stu[i].iEng+stu[i].iMat)/3.0f;   //計算平均
		pStu[i] = &stu[i];
	}
	SortByAve(stu); printf("\n");
	SortByName(pStu);

	//再次輸出依照平均成績排序的結果，以驗證 stu 的內容並未被 SortByName 所改變
	printf("\n");
	printf("  姓名  國文  英文  數學  平均成績\n");
	for( i = 0 ; i < 5 ; i++) 
		printf("%6s  %-5d %-5d %-5d %5.2f\n",stu[i].cName,stu[i].iChi,stu[i].iEng,stu[i].iMat,stu[i].fAve);

	system("pause");return(0);
}

void SortByAve(struct StuInfo stu[])
{
	struct StuInfo temp;
	int i,j, iMax;
	for(i = 0; i < 4 ; i++) {   
		iMax = i;
		for (j = i + 1; j < 5 ; j++) { 
			if ( stu[j].fAve > stu[iMax].fAve ) iMax = j;
		}
		temp = stu[i];
		stu[i] = stu[iMax];
		stu[iMax] = temp;
	}
	printf("  姓名  國文  英文  數學  平均成績\n");
	for( i = 0 ; i < 5 ; i++) 
		printf("%6s  %-5d %-5d %-5d %5.2f\n",stu[i].cName,stu[i].iChi,stu[i].iEng,stu[i].iMat,stu[i].fAve);
}

void SortByName(struct StuInfo *pstu[])
{
	struct StuInfo *temp;
	int i,j, iMin;
	for(i = 0; i < 4 ; i++) {   
		iMin = i;
		for (j = i + 1; j < 5 ; j++) { 
			if ( strcmp(pstu[iMin]->cName,pstu[j]->cName) > 0 ) iMin = j;
		}
		temp = pstu[i];
		pstu[i] = pstu[iMin];
		pstu[iMin] = temp;
	}
	printf("  姓名  國文  英文  數學  平均成績\n");
	for( i = 0 ; i < 5 ; i++) 
		printf("%6s  %-5d %-5d %-5d %5.2f\n",pstu[i]->cName,pstu[i]->iChi,pstu[i]->iEng,pstu[i]->iMat,pstu[i]->fAve);
}