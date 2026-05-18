#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
int main(void)
{
	time_t curtime;
	struct tm *pTime;
	while(1){
		system("cls"); //清除畫面
		time(&curtime);
		pTime = localtime(&curtime);
		printf("%02d:%02d:%02d",pTime->tm_hour,pTime->tm_min,pTime->tm_sec);	 //顯示時、分、秒	
		Sleep(950);
	}
	system("pause"); return(0);
}