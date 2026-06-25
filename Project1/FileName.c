//軟創二_513170380_宋嘉竑
#define _CRT_SECURE_NO_WARNINGS

#include<stdio.h>
#include<stdlib.h>
#include <time.h>
struct Battle {
	int playerHp, bossHp;
	int skill[3];
	int atk[3];
};
void exeBattle(struct Battle* b);

int main(void) {
	srand(time(NULL));
	int cas;
	do {
		printf("(1)開始討罰魔王，(2)離開遊戲");
		scanf("%d", &cas);
	} while (cas!=1&&cas!=2);
	//判斷是否結束遊戲
	if (cas == 2)
		return 0;
	//遊戲開始
	struct Battle data = { 100,150 };
	int round = 1;
	int boolean = 1;
	while (boolean) {
		printf("\n======= 第%d回合======= \n", round++);
		printf("目前血量 - 勇者血量 : %d |魔王血量 : %d\n", data.playerHp, data.bossHp);
		int skillnum[3];
		printf("請輸入三個不重複的連續技能招式代碼(1-5)\n");
		for (int i = 0;i < 3;i++) {
			int check;
			do {
				check = 0;
				printf("第 %d 步招式 : ",i+1);
				scanf("%d", &skillnum[i]);
				if (skillnum[i] > 5 || skillnum[i] < 1)
					check = 1;
				for (int k = 0;k < i;k++)
					if (skillnum[k] == skillnum[i])
						check = 1;
			} while (check);
			data.skill[i] = skillnum[i];
		}
		exeBattle(&data);
		//判斷是否結束以及結局
		if (data.bossHp <= 0 && data.playerHp <= 0) {
			printf("同歸於盡！雙方同時倒下了！\n");
			boolean = 0;
		}
		else if (data.bossHp <= 0) {
			printf("恭喜！勇者成功擊敗魔王！\n");
			boolean = 0;
		}
		else if (data.playerHp <= 0) {
			printf("遺憾！勇者戰敗，下次再接再厲！\n");
			boolean = 0;
		}
	}
	system("PAUSE");
	return 0;
}

void exeBattle(struct Battle* b) {
	int atk = 0;
	int patk = 0, batk = 0;
	//計算勇者傷害並進行攻擊
	for (int i = 0;i < 3;i++)
		atk += b->skill[i];
	atk *= 4;
	patk = atk;
	b->bossHp -= atk;
	//計算魔王傷害並進行反擊
	atk = 0;
	for (int i = 0;i < 3;i++) {
		int check;
		do {
			check = 0;
			b->atk[i] = 10 + rand() % 21;
			for (int k = 0;k < i;k++)
				if (b->atk[k] ==b->atk[i])
					check = 1;
		} while (check);
		atk += b->atk[i];
	}
	atk /= 3;
	batk = atk;
	b->playerHp -= atk;
	printf("\n[戰鬥報告]勇者造成 %d 傷害 ! 魔王反擊造成了 %d 傷害\n", patk, batk);
}