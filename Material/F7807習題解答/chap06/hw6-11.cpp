#include <stdio.h>
#include <stdlib.h>
int main(void)
{
	int i,j,max;
	int stu[5][4],t;
	for( i = 0; i < 5 ; i++){
		stu[i][0]=i+1;
		printf("輸入編號 %d 號學生的國文成績: ",i+1);
		scanf("%2d",&stu[i][1]);
		printf("輸入編號 %d 號學生的國文成績: ",i+1);
		scanf("%2d",&stu[i][2]);
		stu[i][3]=stu[i][1]+stu[i][2]; // 總成績
		fflush(stdin);
	}
	for( i = 0 ; i < 5 ; i++ ) {
		max = i; /* 假設目前最大是 A[max] */
		for( j = i+1 ; j < 5 ; j++ ) 
			if( stu[max][3] < stu[j][3]) max = j;
		t = stu[max][0]; stu[max][0] = stu[i][0]; stu[i][0] = t;  // 資料交換
		t = stu[max][1]; stu[max][1] = stu[i][1]; stu[i][1] = t;
		t = stu[max][2]; stu[max][2] = stu[i][2]; stu[i][2] = t;
		t = stu[max][3]; stu[max][3] = stu[i][3]; stu[i][3] = t;
	}
	printf("編號 國文 數學 總分\n");
	for( i = 0; i < 5; i++)
		printf("%4d %4d %4d %4d\n",stu[i][0],stu[i][1],stu[i][2],stu[i][3]);
	system("pause"); return 0;
}