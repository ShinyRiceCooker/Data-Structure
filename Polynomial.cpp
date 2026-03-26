#include<iostream>
using namespace std;
const int MAX_SIZE = 50;
//线性表的应用：多项式

//顺序存储
struct Poly 
{
	float coef;
	int expn;
};
struct Sqlist 
{
	Poly a[MAX_SIZE];
	int length;
};

//链式存储
struct poly {
	float coef;
	int expn;
	struct poly* next;
};
/*
指数不同：链表的合并
指数相同：系数相加，和为0，去掉结点，和不为零，修改结点系数
从头遍历a、b，系数相同相加，构造结点插入c;系数不同复制指数大的插入c
*/

//构造新结点接入一个poly之后
void attach(float coef, int expn, poly* &c)
{
	poly* temp = new poly;
	temp->coef = coef;
	temp->expn = expn;
	c->next = temp;
	c = c->next;
}

poly* padd(poly* a, poly* b) {
	poly *c,*rear, *temp;
	float sum;
	rear = new poly;
	c = rear;
	while (a && b)
	{
		if (a->expn == b->expn)
		{
			sum = a->coef + b->coef;
			if (sum != 0)
				attach(sum, a->expn, rear);
			a = a->next;
			b = b->next;
		}
		else if (a->expn >= b->expn)
		{
			attach(a->coef, a->expn, rear);
			a = a->next;
		}
		else 
		{
			attach(b->coef, b->expn, rear);
			b = b->next;
		}

	}
	for (; a; a = a->next)
		attach(a->coef, a->expn, rear);
	for (; b; b = b->next)
		attach(b->coef, b->expn, rear);
	rear->next = NULL;
	temp = c;
	c = c->next;
	free(temp);
	return c;
};
