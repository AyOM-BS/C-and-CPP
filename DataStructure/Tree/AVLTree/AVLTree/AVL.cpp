#include "AVL.h"

int GetHeight(AVL* node)
{
	if (node == NULL)
	{
		return -1;
	}
	else
	{
		return node->height;
	}
}
void UpdateHeight(AVL* root)
{
	root->height = GetHeight(root->left) > GetHeight(root->right) ?
		GetHeight(root->left) + 1 : GetHeight(root->right) + 1;
}
AVL* MakeEmpty(AVL* root)
{
	if (root != NULL)
	{
		MakeEmpty(root->left);
		MakeEmpty(root->right);
		free(root);
	}
	return NULL;
}
AVL* Find(int x, AVL* root)
{
	if (root == NULL)
	{
		return NULL;
	}
	else
	{
		if (x < root->val)
		{
			return Find(x, root->left);
		}
		else if (x > root->val)
		{
			return Find(x, root->right);
		}
		else
		{
			return root;
		}
	}
}
AVL* FindMin(AVL* root)
{
	if (root == NULL)
	{
		return NULL;
	}
	else
	{
		if (root->left != NULL)
		{
			return FindMin(root->left);
		}
		else
		{
			return root;
		}
	}
}
AVL* FindMax(AVL* root)
{
	if (root == NULL)
	{
		return NULL;
	}
	else
	{
		if (root->right != NULL)
		{
			return FindMax(root->right);
		}
		else
		{
			return root;
		}
	}
}
AVL* RightSingleRotate(AVL* root)
{
	AVL* k1 = root;
	AVL* k2 = k1->left;
	k1->left = k2->right;
	k2->right = k1;
	UpdateHeight(k1);
	UpdateHeight(k2);
	return k2;
}
AVL* LeftSingleRotate(AVL* root)
{
	AVL* k1 = root;
	AVL* k2 = k1->right;
	k1->right = k2->left;
	k2->left = k1;
	UpdateHeight(k1);
	UpdateHeight(k2);
	return k2;
}
AVL* RightDoubleRotateLeft(AVL* root)
{
	AVL* k3 = root;
	k3->right = RightSingleRotate(k3->right);
	return LeftSingleRotate(k3);

}
AVL* LeftDoubleRotateRight(AVL* root)
{
	AVL* k3 = root;
	k3->left = LeftSingleRotate(k3->left);
	return RightSingleRotate(k3);
}
AVL* Insert(int x, AVL* root)
{
	if (root == NULL)
	{
		AVL* tmp = (AVL*)malloc(sizeof(AVL));
		tmp->val = x;
		tmp->left = tmp->right = NULL;
		tmp->height = 0;
		return tmp;
	}
	else
	{
		if (x < root->val)
		{
			root->left = Insert(x, root->left);
			if (GetHeight(root->left) - GetHeight(root->right) == 2)
			{
				if(x < root->left->val)
					root = RightSingleRotate(root);
				else
					root = LeftDoubleRotateRight(root);
			}
		}
		else if (x > root->val)
		{
			root->right = Insert(x, root->right);
			if (GetHeight(root->right) - GetHeight(root->left) == 2)
			{
				if(x > root->right->val)
					root = LeftSingleRotate(root);
				else
					root = RightDoubleRotateLeft(root);
			}
		}
		else
		{
			printf("the data is existed");
		}
		UpdateHeight(root);
	}
	return root;
}
AVL* Delete(int x, AVL* root)
{
	if (root == NULL)
	{
		printf("error");
		return NULL;
	}
	else
	{
		if (x < root->val)
		{
			root->left = Delete(x, root->left);
		}
		else if (x > root->val)
		{
			root->right = Delete(x, root->right);
		}
		else
		{
			if (root->left == NULL && root->right == NULL)
			{
				free(root);
				root = NULL;
				return NULL;
			}
			else if (root->left == NULL && root->right != NULL)
			{
				AVL* tmp = root->right;
				free(root);
				root = tmp;
			}
			else if (root->left != NULL && root->right == NULL)
			{
				AVL* tmp = root->left;
				free(root);
				root = tmp;
			}
			else
			{
				AVL* tmp = FindMin(root->right);
				root->val = tmp->val;
				root->right = Delete(tmp->val, root->right);
			}
		}
		UpdateHeight(root);
		if (GetHeight(root->left) - GetHeight(root->right) == 2)
		{
			if (GetHeight(root->left->left) >= GetHeight(root->left->right))
			{
				root = RightSingleRotate(root);
			}
			else
			{
				root = LeftDoubleRotateRight(root);
			}
		}
		else if (GetHeight(root->right) - GetHeight(root->left) == 2)
		{
			if (GetHeight(root->right->right) >= GetHeight(root->right->left))
			{
				root = LeftSingleRotate(root);
			}
			else
			{
				root = RightDoubleRotateLeft(root);
			}
		}
	}
	return root;
}
void Print(AVL* root)
{
	if (root == NULL)
	{
		return;
	}
	else
	{
		Print(root->left);
		printf("%d ", root->val);
		Print(root->right);
	}
}