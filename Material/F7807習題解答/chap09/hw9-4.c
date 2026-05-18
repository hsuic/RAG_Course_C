#include <stdio.h>
#include <stdlib.h>

struct CharacterInfo{
	char cName[16];
	float fx,fy;
};
struct PlayerInfo{
	struct CharacterInfo info;
	int iLife;
	int iMagic;
};

int main(void){
	struct PlayerInfo player={"Angel",5,3,100,500};
	printf("角色名稱 : %s\n",player.info.cName);
	printf("    位置 : (%3.1f, %3.1f)\n",player.info.fx, player.info.fy);
	printf("  生命值 : %d \n",player.iLife);
	printf("  魔法值 : %d \n",player.iMagic);
	system("pause");
	return 0;
}