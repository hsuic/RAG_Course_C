#include <stdio.h>
#include <stdlib.h>
#define STR_CHI "國文成績: "
#define STR_MAT "數學成績: "
#define STR_ENG "英文成績: "
#define STR_TOT "  總成績: "
#define STR_AVE "平均成績: "
int main(void)
{
	float fChi, fMath, fEng, fTotal, fAve;
	fChi = fMath = fEng = fTotal = fAve = 0.0f;
	printf("輸入%s ",STR_CHI); scanf("%4f",&fChi);fflush(stdin);
	printf("輸入%s ",STR_MAT); scanf("%4f",&fMath);fflush(stdin);
	printf("輸入%s ",STR_ENG); scanf("%4f",&fEng);fflush(stdin);
	fTotal = fChi + fMath + fEng;
	fAve = fTotal / 3.0f;
	printf("====================\n");
	printf("%14s%6.2f\n",STR_CHI,fChi);
	printf("%14s%6.2f\n",STR_MAT,fMath);
	printf("%14s%6.2f\n",STR_ENG,fEng);
	printf("====================\n");
	printf("%14s%6.2f\n",STR_TOT,fTotal);
	printf("%14s%6.2f\n",STR_AVE,fAve);
	system("pause");
	return(0);
}
