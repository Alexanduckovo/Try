#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include<stdlib.h>
#include<string.h>
using namespace std;
typedef struct Enemy
{
	char name[20];
	int dmg;
	int mgc;
	struct Enemy* next;

}Enemy;
Enemy *add_Enemy(Enemy* head,const char* name,int dmg,int mgc) {
	Enemy* NewNode = (Enemy*)malloc(sizeof(Enemy));
	snprintf(NewNode->name, sizeof(NewNode->name), "%s", name);
	NewNode->dmg = dmg;
	NewNode->mgc = mgc;
	NewNode->next = head;
	return NewNode;
}
void printEnemies(Enemy* head) {
	Enemy* p = head;
	while (p != NULL) {
		printf("\n怪物的名字为：%s\n怪物的伤害值为：%d\n怪物的魔法值为：%d\n", p->name, p->dmg, p->mgc);
		p = p->next;
	}
}
Enemy* delete_Enemy(Enemy* head, const char* target_name) {
	if (head==NULL)
	{
		printf("无敌人可删除");
		return head;
	}
	Enemy* curr = head, *prev = NULL;
	if (strcmp(curr->name, target_name) == 0)
	{
		head = curr->next;
		free(curr);
		printf("已删除敌人：%s", target_name);
		return head;
	}
	while (curr != NULL && strcmp(curr->name, target_name) != 0)
	{
		prev = curr;
		curr = curr->next;
	}
	if (curr==NULL)
	{
		printf("\n未找到敌人");
		return head;
	}
	prev->next = curr->next;
	free(curr);
	printf("\n成功删除敌人%s\n", target_name);
	return head;
}
void sort_Enemy_by_dmg(Enemy* head) {
	if (head == NULL || head->next == NULL) {
		printf("无需排序\n");
		return;
	}

	Enemy* sorted = head;
	while (sorted != NULL) {
		Enemy* max_node = sorted; 
		Enemy* curr = sorted->next;
		while (curr != NULL) {
			if (curr->dmg > max_node->dmg) { 
				max_node = curr;
			}
			curr = curr->next;
		}

		if (max_node != sorted) {
			char temp_name[20];
			strncpy(temp_name, sorted->name, sizeof(temp_name) - 1);
			temp_name[sizeof(temp_name) - 1] = '\0';
			strncpy(sorted->name, max_node->name, sizeof(sorted->name) - 1);
			sorted->name[sizeof(sorted->name) - 1] = '\0';
			strncpy(max_node->name, temp_name, sizeof(max_node->name) - 1);
			max_node->name[sizeof(max_node->name) - 1] = '\0';

			int temp_dmg = sorted->dmg;
			sorted->dmg = max_node->dmg;
			max_node->dmg = temp_dmg;

			int temp_mgc = sorted->mgc;
			sorted->mgc = max_node->mgc;
			max_node->mgc = temp_mgc;
		}
		sorted = sorted->next;
	}
	printf("链表已按伤害值从高到低排序完成！\n");
}
int main() {
	Enemy* head = NULL;
	head = add_Enemy(head, "史莱姆", 10, 5);
	head = add_Enemy(head, "骷髅怪", 20, 0);
	head = add_Enemy(head, "一只龙？!", 200, 100);
	head = add_Enemy(head, "猪", 8, 0);
	printEnemies(head);
	delete_Enemy(head, "史莱姆");
	printEnemies(head);
	sort_Enemy_by_dmg(head);
	printEnemies(head);
}