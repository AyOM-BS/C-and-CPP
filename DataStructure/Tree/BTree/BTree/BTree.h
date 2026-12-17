#pragma once
#include <stdio.h>
#include <stdlib.h>

#define	N 3
typedef struct BTree
{
	int val[N];
	struct BTree* arr[N+1];
	int count = 0;
	bool leaf;
}B;

B* Find(int val, B* root, int* pos);
void SplitChild(B* root, int pos);
void InsertNonFull(B* root, int val);
B* Insert(int val, B* root);
void RefreshKey(B* root);
void BanlanceChild(B* parent, int pos);
bool Delete1(int val, B* root);
B* Delete(int val, B* root);
void Print(B* root);