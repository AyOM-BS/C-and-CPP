#pragma once
#include <stdio.h>
#include <stdlib.h>

typedef struct AVLTree
{
	int val;
	struct AVLTree* left;
	struct AVLTree* right;
	int height;
}AVL;
int GetHeight(AVL* node);
void UpdateHeight(AVL* root);
AVL* MakeEmpty(AVL* root);
AVL* Find(int x, AVL* root);
AVL* FindMin(AVL* root);
AVL* FindMax(AVL* root);
AVL* RightSingleRotate(AVL* root);
AVL* LeftSingleRotate(AVL* root);
AVL* RightDoubleRotateLeft(AVL* root);
AVL* LeftDoubleRotateRight(AVL* root);
AVL* Insert(int x, AVL* root);
AVL* Delete(int x, AVL* root);
void Print(AVL* root);