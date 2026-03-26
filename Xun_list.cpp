#include<iostream>
using namespace std;
//结点
template<typename T>
class linkNode {
public:
	T* element;                                         //结点存储的数据
	linkNode* next;                                     //指向下一个结点的指针
	linkNode(T& data, linkNode* nextptr = NULL) {      //构造函数1
		element = &data;
		next = nextptr;
	};
	linkNode(linkNode* nextval = NULL) { next = nextval; };//构造函数2
	~linkNode() {};
};

//循环链表类：尾结点指向头节点
// 任意位置可访问所有元素
//为空的判断条件为：头节点的next是否指向头节点