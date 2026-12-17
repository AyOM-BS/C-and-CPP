#pragma once
#include <stdio.h>
#include <stdlib.h>

typedef struct SpalyTree
{
	int val;
	struct SpalyTree* left;
	struct SpalyTree* right;
	struct SpalyTree* parent;
}tree;

tree* MakeEmpty(tree* root);
tree* Find(int x, tree* root);
tree* FindMin(tree* root);
tree* FindMax(tree* root);
tree* RightSingleRotate(tree* root);
tree* LeftSingleRotate(tree* root);
tree* RightDoubleRotateLeft(tree* root);
tree* LeftDoubleRotateRight(tree* root);
tree* Splay(tree* root);
tree* Insert2(int x, tree* root, tree** target);
tree* Insert(int x, tree* root);
tree* Delete(int x, tree* root);
void Print(tree* root);