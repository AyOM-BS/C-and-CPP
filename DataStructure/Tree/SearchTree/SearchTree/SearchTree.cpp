#include "SearchTree.h"

tree* MakeEmpty(tree* T)
{
	if (T != NULL)
	{
		MakeEmpty(T->left);
		MakeEmpty(T->right);
		free(T);
	}
	return NULL;
}
tree* Find(int x, tree* T)
{
	if (T == NULL)
	{
		return NULL;
	}
	else if(T->val > x)
	{
		return Find(x, T->left);
	}
	else if(T->val < x)
	{
		return Find(x, T->right);
	}
	else
	{
		return T;
	}
}
tree* FindMin(tree* T)
{
	if (T == NULL)
	{
		return NULL;
	}
	else if (T->left != NULL)
	{
		return FindMin(T->left);
	}
	else
	{
		return T;
	}
}
tree* FindMax(tree* T)
{
	if (T == NULL)
	{
		return NULL;
	}
	else if (T->right != NULL)
	{
		return FindMax(T->right);
	}
	else
	{
		return T;
	}
}
tree* Insert(int x, tree* T)
{
	if (T == NULL)
	{
		T = (tree*)malloc(sizeof(tree));
		T->left = NULL;
		T->right = NULL;
		T->val = x;
	}
	else
	{
		if (T->val > x)
		{
			T->left = Insert(x, T->left);
		}
		else if (T->val < x)
		{
			T->right = Insert(x, T->right);
		}
		else
		{
			printf("The value is existed.");
		}
	}
	return T;
}
tree* Delete(int x, tree* T)
{
	if (T == NULL)
	{
		printf("Tree is empty.");
	}
	else
	{
		if (T->val > x)
		{
			T->left = Delete(x, T->left);
		}
		else if (T->val < x)
		{
			T->right = Delete(x, T->right);
		}
		else
		{
			if (T->left == NULL && T->right == NULL)
			{
				free(T);
				T = NULL;
			}
			else if (T->left != NULL && T->right == NULL)
			{
				tree* tmp = T;
				T = T->left;
				free(tmp);
			}
			else if (T->left == NULL && T->right != NULL)
			{
				tree* tmp = T;
				T = T->right;
				free(tmp);
			}
			else
			{
				tree* tmp = FindMin(T->right);
				T->val = tmp->val;
				T->right = Delete(T->val, T->right);
			}
		}
	}
	return T;
}
void PrintTree(tree* T)
{
	if (T == NULL)
	{
		printf("Tree is empty.");
	}
	else
	{
		if (T->left != NULL)
		{
			PrintTree(T->left);
		}
		printf("%d ", T->val);
		if (T->right != NULL)
		{
			PrintTree(T->right);
		}
	}
}