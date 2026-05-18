#include <stdio.h>
#include <stdlib.h>
struct PcInfo{
	char cCpuBrand[10]; // CPU廠牌
	int	 iRam;	        // 記憶體大小
	char cOsName[20];	// 作業系統名稱
	int  iHarddisk;      // 硬碟大小
};
int main(void)
{
	struct PcInfo comp; // 宣告結構變數 comp
	printf("輸入CPU廠牌: ");
	scanf("%s",comp.cCpuBrand); fflush(stdin); // 輸入CPU廠牌
	printf("記憶體大小(G): ");
	scanf("%d",&comp.iRam); fflush(stdin); // 輸入記憶體大小
	printf("作業系統名稱: ");
	gets(comp.cOsName); fflush(stdin); // 輸入作業系統名稱
	printf("硬碟大小(G): ");
	scanf("%d",&comp.iHarddisk); // 輸入硬碟大小
	printf("\nCPU廠牌為 %s\n記憶體大小為 %dG\n作業系統名稱為 %s\n硬碟大小為 %dG\n",comp.cCpuBrand,comp.iRam,comp.cOsName,comp.iHarddisk);
	system("pause"); return(0);
}