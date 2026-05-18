#include <stdio.h>
#include <stdlib.h>
#include <time.h> /* for time 函式 */
int main(void)
{
	int iPWin, iCWin;
	int iPlayer, iComp; // 玩家與電腦的出拳狀態
	iPWin = iCWin = 0; // 設定電腦與玩家目前都沒有人贏 
	srand((unsigned)time(NULL)); // 設定亂數產生的起點
	while( (iPWin <= 2) && (iCWin <= 2) ) 
	{
		iComp = rand()%3+1; // 取得電腦的出拳狀態
		printf("1:剪刀, 2:石頭, 3:布. 你出的是: ");
		scanf("%d",&iPlayer);
		if( iPlayer-iComp == 0 ) { /* 玩家與電腦都出一樣 */
			if( iComp==1 )printf("你出剪刀, 電腦也出剪刀,平手!\n");
			else if( iComp==2 )printf("你出石頭, 電腦也出石頭,平手!\n");
			else printf("你出布, 電腦也出布,平手!\n");
		}
		else {
			if( iPlayer == 1 ) iPlayer = 4; /* 設定iPlayer 為 4 */
			/*	這時玩家的剪刀,石頭與布的代碼是 4、2、3
				所以只要是玩家贏，iPlayer-iComp 相減的結果一定是 1
				玩家的剪刀(4) - 電腦出布  (3) = 1
				玩家的石頭(2) - 電腦出剪刀(1) = 1
				玩家的布  (3) - 電腦出石頭(2) = 1 
			*/
			if( iPlayer-iComp == 1 ) { 
				if( iComp==1 ) printf("你出石頭, 電腦出剪刀,你贏了!");
				else if( iComp==2 )printf("你出布, 電腦出石頭,你贏了!");
				else printf("你出剪刀, 電腦出布,你贏了!");
				iPWin++;
				printf(" 目前你贏%2d 次\n",iPWin);
			}
			else { 
				if( iComp==1 ) printf("你出布, 電腦出剪刀,電腦贏!");
				else if( iComp==2 )printf("你出剪刀, 電腦出石頭,電腦贏!");
				else printf("你出石頭, 電腦出布,電腦贏!");
				iCWin++;
				printf(" 目前電腦贏%2d 次\n",iCWin);
			}
		}
	}
	if(iPWin == 3) printf("恭喜!你贏電腦嘍!\n");
	else printf("這次輸了沒關係,下次繼續努力!\n");
    system("pause");
	return 0;
}