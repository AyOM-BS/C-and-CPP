#include "LeftHeap.h"

LeftHeap* Init(LeftHeap* LH)
{
	LH = (LeftHeap*)malloc(sizeof(LeftHeap));
	LH->left = LH->right = NULL;
	LH->npl = 0;
	LH->val = 0;
	return LH;
}
int NPL(LeftHeap* LH)
{
	if (LH == NULL)
	{
		return -1;
	}
	if ((LH->left == NULL && LH->right == NULL)
		|| (LH->left != NULL && LH->right == NULL)
		|| (LH->right != NULL && LH->left == NULL))
	{
		return 0;
	}
	int left = NPL(LH->left) + 1;
	int right = NPL(LH->right) + 1;
	return left < right ? left : right;
}
int Check(LeftHeap* LH)
{
	if (LH == NULL)
	{
		return 1;
	}
	if (NPL(LH->left) >= NPL(LH->right))
	{
		return 1;
	}
	return 0;
}
LeftHeap* Update(LeftHeap* LH)
{
	if (Check(LH) == 0)
	{
		LeftHeap* right = LH->right;
		LeftHeap* left = LH->left;
		LH->left = right;
		LH->right = left;
	}
	LH->npl = NPL(LH);
	return LH;
}
LeftHeap* Merge1(LeftHeap* LH1, LeftHeap* LH2)
{
	if (LH1->left == NULL)
	{
		LH1->left = LH2;
		return Update(LH1);
	}
	LH1->right = Merge(LH1->right, LH2);
	return Update(LH1);
}
LeftHeap* Merge(LeftHeap* LH1, LeftHeap* LH2)
{
	if (LH1 == NULL)
	{
		return LH2;
	}
	if (LH2 == NULL)
	{
		return LH1;
	}
	if (LH1->val < LH2->val)
	{
		return Merge1(LH1, LH2);
	}
	else
	{
		return Merge1(LH2, LH1);
	}
}
LeftHeap* Insert(LeftHeap* LH, DataType val)
{
	LeftHeap* node = NULL;
	node = Init(node);
	node->val = val;
	LH = Merge(LH, node);
	return LH;
}
DataType DeleteMin(LeftHeap** LH)
{
	if (LH == NULL || *LH == NULL)
	{
		return -1;
	}
	DataType min = (*LH)->val;
	LeftHeap* left = (*LH)->left;
	LeftHeap* right = (*LH)->right;
	free(*LH);
	*LH = Merge(left, right);
	return min;
}