#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
typedef int datatype;
typedef struct Stack
{
	datatype* data;
	int top;
	int capacity;
}S;
void stack_init(S* s);
void stack_destroy(S* s);
void stack_push(S* s, datatype val);
void stack_pop(S* s);
datatype stack_top(S* s);
int stack_size(S* s);
bool stack_empty(S* s);