#include "Spaly.h"

tree* MakeEmpty(tree* root)
{
	if (root != NULL)
	{
		MakeEmpty(root->left);
		MakeEmpty(root->right);
		free(root);
	}
	return NULL;
}
tree* RightSingleRotate(tree* root)
{
	tree* k1 = root;
	tree* k2 = root->left;
	tree* oldparent = root->parent;
	k1->left = k2->right;
	if (k2->right != NULL)
	{
		k2->right->parent = k1;
	}
	k2->right = k1;
	k2->parent = root->parent;
	k1->parent = k2;
	if (oldparent)
	{
		if (oldparent->left == k1)
			oldparent->left = k2;
		else
			oldparent->right = k2;
	}
	return k2;
}
tree* LeftSingleRotate(tree* root)
{
	tree* k1 = root;
	tree* k2 = root->right;
	tree* oldparent = root->parent;
	k1->right = k2->left;
	if (k2->left)
	{
		k2->left->parent = k1;
	}
	k2->left = k1;
	k1->parent = k2;
	k2->parent = oldparent;
	if (oldparent)
	{
		if (oldparent->left == k1)
			oldparent->left = k2;
		else
			oldparent->right = k2;
	}
	return k2;
}
tree* RightDoubleRotateLeft(tree* root)
{
	tree* k3 = root;
	k3->right = RightSingleRotate(k3->right);
	return LeftSingleRotate(k3);
}
tree* LeftDoubleRotateRight(tree* root)
{
	tree* k3 = root;
	k3->left = LeftSingleRotate(k3->left);
	return RightSingleRotate(k3);
}
tree* Splay(tree* root)
{
	if (root == NULL)
	{
		return NULL;
	}
	while (root->parent != NULL)
	{
		tree* grand = root->parent->parent;
		if (grand == NULL)
		{
			if (root == root->parent->left)
			{
				root = RightSingleRotate(root->parent);
			}
			else
			{
				root = LeftSingleRotate(root->parent);
			}
		}
		else
		{
			if (root == root->parent->left && root->parent == grand->left)
			{
				tree* tmp = RightSingleRotate(grand);
				root = RightSingleRotate(tmp);
			}
			else if (root == root->parent->right && root->parent == grand->right)
			{
				tree* tmp = LeftSingleRotate(grand);
				root = LeftSingleRotate(tmp);
			}
			else if (root == root->parent->left && root->parent == grand->right)
			{
				root = RightDoubleRotateLeft(grand);
			}
			else if(root == root->parent->right && root->parent == grand->left)
			{
				root = LeftDoubleRotateRight(grand);
			}
		}
	}
	return root;
}
tree* Find(int x, tree* root)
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
			root = Splay(root);
			return root;
		}
	}
}
tree* FindMin(tree* root)
{
	if (root == NULL)
	{
		return NULL;
	}
	else
	{
		if (root->left != NULL)
			return FindMin(root->left);
		else
			return root;
	}
}
tree* FindMax(tree* root)
{
	if (root == NULL)
	{
		return NULL;
	}
	else
	{
		if (root->right != NULL)
			return FindMax(root->right);
		else
			return root;
	}
}
tree* Insert2(int x, tree* root, tree** target)
{
	if (root == NULL)
	{
		tree* tmp = (tree*)malloc(sizeof(tree));
		root = tmp;
		root->val = x;
		root->left = NULL;
		root->right = NULL;
		root->parent = NULL;
		*target = root;
		return root;
	}
	else
	{
		if (x < root->val)
		{
			root->left = Insert2(x, root->left, target);
			root->left->parent = root;
			return root;
		}
		else if (x > root->val)
		{
			root->right = Insert2(x, root->right, target);
			root->right->parent = root;
			return root;
		}
		else
		{
			printf("the node is existed");
			return root;
		}
	}
}
tree* Insert(int x, tree* root)
{
	tree* target = NULL;
	root = Insert2(x, root, &target);
	return target == NULL ? root : Splay(target);
}
tree* Delete(int x, tree* root)
{
	tree* target = Find(x, root);
	if (target == NULL)
	{
		return root;
	}
	root = target;
	tree* left = root->left;
	tree* right = root->right;
	free(root);
	if (left)
		left->parent = NULL;
	if (right)
		right->parent = NULL;
	if (right)
	{
		right = Splay(FindMin(right));
		right->left = left;
		if(left)
			left->parent = right;
		return right;
	}
	else
		return left;
}
void Print(tree* root)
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