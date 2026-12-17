#include "BTree.h"

B* Find(int val, B* root, int* pos)
{
	if (root == NULL)
	{
		return NULL;
	}
	if (root->leaf)
	{
		if (*pos > root->count-1)
		{
			*pos = 0;
		}
		while (*pos < root->count)
		{
			if (val == root->val[*pos])
			{
				return root;
			}
			(*pos)++;
		}
		return NULL;
	}
	if (val < root->val[0])
	{
		return Find(val, root->arr[0], pos);
	}
	for (int i = 0; i < root->count - 1; i++)
	{
		if (val >= root->val[i] && val < root->val[i+1])
		{
			return Find(val, root->arr[i+1], pos);
		}
	}
	if (val >= root->val[root->count - 1])
	{
		return Find(val, root->arr[root->count], pos);
	}
	return NULL;
}
void SplitChild(B* root, int pos)
{
	B* right = root->arr[pos];
	int midval = right->val[N / 2];
	//创建新节点
	B* left = (B*)malloc(sizeof(B));
	for (int i = 0; i < N; i++)
	{
		left->val[i] = 0;
	}
	for (int i = 0; i < N + 1; i++)
	{
		left->arr[i] = NULL;
	}
	left->leaf = root->arr[pos]->leaf;
	left->count = N / 2;
	//赋值
	for (int i = 0; i < left->count; i++)
	{
		left->val[i] = root->arr[pos]->val[i];
	}
	//对于非叶子节点的处理
	if (!left->leaf)
	{
		for (int i = 0; i < left->count + 1; i++)
		{
			left->arr[i] = root->arr[pos]->arr[i];
		}
	}
	if (right->leaf)
	{
		right->count = N - N / 2;
		int cur = N / 2;
		for (int i = 0; i < right->count; i++)
		{
			right->val[i] = right->val[cur++];
		}
	}
	else
	{
		right->count = N - N / 2 - 1;
		int cur = N / 2 + 1;
		for (int i = 0; i < right->count; i++)
		{
			right->val[i] = right->val[cur++];
		}
		cur = N / 2 + 1;
		for (int i = 0; i < right->count + 1; i++)
		{
			right->arr[i] = right->arr[cur++];
		}
		for (int i = right->count + 1; i < N + 1; i++)
		{
			right->arr[i] = NULL;
		}
	}
	//父节点为新孩子腾位置
	for (int i = root->count; i > pos; i--)
	{
		root->val[i] = root->val[i - 1];
	}
	for (int i = root->count + 1; i > pos; i--)
	{
		root->arr[i] = root->arr[i - 1];
	}
	root->val[pos] = midval;
	root->arr[pos] = left;
	root->arr[pos + 1] = right;
	root->count++;
}
void InsertNonFull(B* root, int val)
{
	if (root->leaf)
	{
		int i = 0;
		int cur = root->count - 1;
		for (; i <= cur && root->val[i] < val; i++)
		{
			;
		}
		while (cur >= i)
		{
			root->val[cur+1] = root->val[cur];
			cur--;
		}
		root->val[i] = val;
		root->count++;
		return;
	}
	int i = 0;
	int cur = root->count - 1;
	while (root->val[i] <= val)
	{
		i++;
		if (i == cur+1)
		{
			break;
		}
	}
	if (root->arr[i]->count == N)
	{
		SplitChild(root, i);
		if (val >= root->val[i])
		{
			i++;
		}
	}
	InsertNonFull(root->arr[i], val);
}
B* Insert(int val, B* root)
{
	if (root == NULL)
	{
		root = (B*)malloc(sizeof(B));
		for (int i = 0; i < N; i++)
		{
			root->val[i] = 0;
		}
		for (int i = 0; i < N + 1; i++)
		{
			root->arr[i] = NULL;
		}
		root->val[0] = val;
		root->count = 1;
		root->leaf = true;
		return root;
	}
	int pos = 0;
	if (Find(val, root, &pos) != NULL)
	{
		return root;
	}
	//先判断再插入
	if (root->count == N)
	{
		B* parent = (B*)malloc(sizeof(B));
		for (int i = 0; i < N; i++)
		{
			parent->val[i] = 0;
		}
		for (int i = 0; i < N+1; i++)
		{
			parent->arr[i] = NULL;
		}
		parent->arr[0] = root;
		parent->count = 0;
		parent->leaf = false;
		SplitChild(parent, 0);
		root = parent;
	}
	InsertNonFull(root, val);
	return root;
}
void RefreshKey(B* root)
{
	if (root->leaf)
	{
		return;
	}
	for (int i = 0; i < root->count; i++)
	{
		B* child = root->arr[i + 1];
		int min = 0;
		while (!child->leaf)
		{
			child = child->arr[0];
		}
		min = child->val[0];
		root->val[i] = min;
	}
}
void BanlanceChild(B* parent, int pos)
{
	B* child = parent->arr[pos];
	//借左兄弟最大值
	if (pos > 0 && parent->arr[pos - 1]->count > N / 2)
	{
		B* left = parent->arr[pos - 1];
		if (child->leaf)
		{
			for (int end = child->count; end > 0; end--)
			{
				child->val[end] = child->val[end - 1];
			}
			child->val[0] = left->val[left->count - 1];
			child->count++;
			left->count--;
		}
		else
		{
			for (int end = child->count+1; end > 0; end--)
			{
				child->arr[end] = child->arr[end - 1];
			}
			child->arr[0] = left->arr[left->count];
			left->arr[left->count] = NULL;
			child->count++;
			left->count--;
		}
		RefreshKey(child);
		RefreshKey(left);
		RefreshKey(parent);
		return;
	}
	//借右兄弟最小值
	if (pos < parent->count && parent->arr[pos + 1]->count > N / 2)
	{
		B* right = parent->arr[pos + 1];
		if (child->leaf)
		{
			child->val[child->count] = right->val[0];
			for (int i = 0; i < right->count - 1; i++)
			{
				right->val[i] = right->val[i + 1];
			}
			child->count++;
			right->count--;
		}
		else
		{
			child->arr[child->count + 1] = right->arr[0];
			for (int i = 0; i < right->count; i++)
			{
				right->arr[i] = right->arr[i + 1];
			}
			right->arr[right->count] = NULL;
			child->count++;
			right->count--;
		}
		RefreshKey(child);
		RefreshKey(right);
		RefreshKey(parent);
		return;
	}
	//左右兄弟都借不到，在左兄弟存在时和左兄弟合并
	if (pos > 0)
	{
		B* left = parent->arr[pos - 1];
		if (left->leaf)
		{
			for (int i = 0; i < child->count; i++)
			{
				left->val[left->count++] = child->val[i];
			}
			for (int i = pos; i < parent->count; i++)
			{
				parent->arr[i] = parent->arr[i + 1];
			}
			parent->arr[parent->count] = NULL;
			parent->count--;
			free(child);
		}
		else
		{
			left->count += 1;
			for (int i = 0; i < child->count+1; i++)
			{
				left->arr[left->count++] = child->arr[i];
			}
			left->count -= 1;
			for (int i = pos; i < parent->count; i++)
			{
				parent->arr[i] = parent->arr[i + 1];
			}
			parent->arr[parent->count] = NULL;
			parent->count--;
			free(child);
		}
		RefreshKey(left);
		RefreshKey(parent);
	}
	//左兄弟不存在，和右兄弟合并
	if (pos == 0)
	{
		B* right = parent->arr[1];
		if (right->leaf)
		{
			for (int i = 0; i < right->count; i++)
			{
				child->val[child->count++] = right->val[i];
			}
			for (int i = pos + 1; i < parent->count; i++)
			{
				parent->arr[i] = parent->arr[i + 1];
			}
			parent->arr[parent->count] = NULL;
			parent->count--;
			free(right);
		}
		else
		{
			child->count += 1;
			for (int i = 0; i < right->count + 1; i++)
			{
				child->arr[child->count++] = right->arr[i];
			}
			child->count -= 1;
			for (int i = pos + 1; i < parent->count; i++)
			{
				parent->arr[i] = parent->arr[i + 1];
			}
			parent->arr[parent->count] = NULL;
			parent->count--;
			free(right);
		}
		RefreshKey(child);
		RefreshKey(parent);
	}
}
bool Delete1(int val, B* root)
{
	//叶子
	if (root->leaf)
	{
		int pos = 0;
		while (pos < root->count && root->val[pos] < val)
		{
			pos++;
		}
		if (pos == root->count)
		{
			return false;
		}
		if (val != root->val[pos])
		{
			return false;
		}
		for (int i = pos; i < root->count-1; i++)
		{
			root->val[i] = root->val[i+1];
		}
		root->count--;
		return true;
	}
	int pos = 0;
	//在非叶子节点找位置
	while (pos < root->count && val >= root->val[pos])
	{
		pos++;
	}
	//递归，看该节点的孩子有无该值
	if (!Delete1(val, root->arr[pos]))
	{
		return false;
	}
	//检查是否满足孩子的count大于等于N/2
	if (root->arr[pos]->count < N / 2)
	{
		BanlanceChild(root, pos);
	}
	RefreshKey(root);
	return true;
}
B* Delete(int val, B* root)
{
	//空树
	if (root == NULL)
	{
		return NULL;
	}
	//没有该值，如果有该值就进行删除
	if (!Delete1(val, root))
	{
		return root;
	}
	//根是叶子，且已经删空
	if (root->leaf && root->count == 0)
	{
		free(root);
		return NULL;
	}
	//根不是叶子，也没有分隔值
	if (!root->leaf && root->count == 0)
	{
		B* newroot = root->arr[0];
		free(root);
		return newroot;
	}
	return root;
}
void Print(B* root)
{
	if (root == NULL)
	{
		return;
	}
	if (root->leaf)
	{
		for (int i = 0; i < root->count; i++)
		{
			printf("%d ", root->val[i]);
		}
	}
	else
	{
		for (int i = 0; i <= root->count; i++)
		{
			Print(root->arr[i]);
		}
	}
}