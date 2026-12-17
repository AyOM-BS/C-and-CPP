#pragma once
#include <stdio.h>
#include <stdlib.h>

#define cp 10

typedef struct ListNode
{
	int val;
	struct ListNode* next;
}List;
typedef struct HashTable
{
	int capacity;
	List* heads;
}HashTable;
int FindPrime(HashTable HT);
int Hash(int val, HashTable HT);
HashTable* Init(HashTable* HT);
HashTable* Destroy(HashTable* HT);
List* Find(int val, HashTable* HT);
HashTable* Insert(int val, HashTable* HT);
HashTable* Delete(int val, HashTable* HT);