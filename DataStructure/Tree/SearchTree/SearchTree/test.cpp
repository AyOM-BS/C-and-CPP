#include "SearchTree.h"

int main()
{
	//不创建tree t;是因为简化初始化和插入，查找操作。否则还需要虚拟头节点。
	tree* t = NULL;
	tree* min = NULL;
	tree* max = NULL;
	t = MakeEmpty(t);
	min = MakeEmpty(min);
	max = MakeEmpty(max);
	t = Insert(5, t);
	t = Insert(3, t);
	t = Insert(4, t);
	t = Insert(2, t);
	t = Insert(10, t);
	t = Delete(2, t);
	PrintTree(t);
	t = MakeEmpty(t);
	min = MakeEmpty(min);
	max = MakeEmpty(max);
	return 0;
}