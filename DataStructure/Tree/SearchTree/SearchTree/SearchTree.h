#pragma once
#include <stdio.h>
#include <stdlib.h>

typedef struct SearchTreeNode
{
	int val;
	struct SearchTreeNode* left;
	struct SearchTreeNode* right;
}tree;
tree* MakeEmpty(tree* T);//清空或初始化二叉查找树
tree* Find(int x, tree* T);//查找二叉查找树中是否存在值为x的结点
tree* FindMin(tree* T);//查找二叉查找树中最小的结点
tree* FindMax(tree* T);//查找二叉查找树中最大的结点
tree* Insert(int x, tree* T);//向二叉查找树中插入值为x的结点
tree* Delete(int x, tree* T);//删除二叉查找树中值为x的结点
void PrintTree(tree* T);//中序遍历打印