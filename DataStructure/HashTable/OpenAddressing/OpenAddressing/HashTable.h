#pragma once
#include <stdio.h>
#include <stdlib.h>

#define cp 10

typedef struct HashTable
{
	int capicity;
	int* arr;
	int size;
}HashTable;
int FindPrime(HashTable HT);
int Hash(int val, HashTable HT);
HashTable* Init(HashTable* HT);
HashTable* Destroy(HashTable* HT);
int Find(int val, HashTable* HT);
HashTable* Insert(int val, HashTable* HT);