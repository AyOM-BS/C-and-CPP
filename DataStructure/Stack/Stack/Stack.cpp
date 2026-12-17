#include "Stack.h"
void stack_init(S* s)
{
	assert(s);
	s->data = NULL;
	s->top = 0;
	s->capacity = 0;
}
void stack_destroy(S* s)
{
	assert(s);
	if (s->data)
	{
		free(s->data);
		s->data = NULL;
	}
	s->top = 0;
	s->capacity = 0;
}
void stack_push(S* s, datatype val)
{
	assert(s);
	if (s->top == s->capacity)
	{
		int newcapacity = s->capacity ? s->capacity * 2 : 4;
		datatype* newdata = (datatype*)realloc(s->data, newcapacity * sizeof(datatype));
		if (newdata == NULL)
		{
			perror("realloc failed");
			exit(EXIT_FAILURE);
		}
		s->capacity = newcapacity;
		s->data = newdata;
	}
	s->data[s->top] = val;
	s->top++;// top指的是下一个空位置，top-1才是栈顶元素
}
void stack_pop(S* s)
{
	assert(s);
	if (s->top == 0)
	{
		printf("Stack is empty, cannot pop\n");
		return;
	}
	s->top--;
}
datatype stack_top(S* s)
{
	assert(s);
	if (s->top == 0)
	{
		printf("Stack is empty, cannot get top element\n");
		exit(EXIT_FAILURE);
	}
	return s->data[s->top - 1];
}
int stack_size(S* s)
{
	assert(s);
	return s->top;
}
bool stack_empty(S* s)
{
	assert(s);
	//if (s->top > 0)
	//{
	//	return false;
	//}
	//else
	//{
	//	return true;
	//}
	return s->top == 0;//逻辑语言代表真假
}