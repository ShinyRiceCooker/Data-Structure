#include<iostream>
using namespace std;
//单链表

//单链表结点类
template<typename T>
class linkNode {
public:
	T* element;                                         //结点存储的数据
	linkNode* next;                                     //指向下一个结点的指针
	linkNode( T& data, linkNode* nextptr = NULL) {      //构造函数1
		element = &data;
		next = nextptr;
	};
	linkNode(linkNode* nextval = NULL) { next = nextval; };//构造函数2
	~linkNode() {};
};


//单链表类
//单链表类中默认包含头节点，头节点不存储数据，只作为链表的起始位置
template<typename T>
class DanLinkedlist {
private:
	linkNode* head;                //指向链表头的指针
	linkNode* tail;                //指向链表尾的指针
	linkNode* current;             //指向当前结点的指针
public:
	list(int sz = 100) {
		head = current = new linkNode;
	};
	~list() {                      //释放所有节点占用的空间
		while (head != NULL) {
			current = head;
			head = head->next;
			delete current;
		}
	};

	void clear() {
		while (head->next != NULL) {
			current = head->next;
			head->next = current->next;
			delete current;
		}
		current = head;
	};

	void insert(T& elem) {          //在当前结点的后面插入新结点
		current->next = new linkNode(elem, current->next);
	};
	T remove() {                    //删除当前结点的下一个结点
		T temp = current->next->element;
		linkNode* ltemp = current->next;
		current->next = ltemp->next;
		delete ltemp;
		return temp;
	};
	void setFirst() {
		current = head;
	};
	void next() {
		current = current->next;
	};
	void previous() {
		linkNode* temp = head;
		if ((current == NULL) || (current == head)) {
			current == NULL;
			return;
		}
		while ((temp != NULL) && (temp->next != current)) //从头遍历
			temp = temp->next;
		current = temp;
	};

	void setPosition(int pos) {
		current = head;
		for (int i = 0; (current != NULL) && (i < pos); i++)
			current = current->next;
	};
	void setValue(const T& elem) {
		current->element = elem;
	};

	int length() {
		linkNode* temp = head->next;        //注意，头节点不计入链表长度
		int i = 0
		for (; temp != NULL; i++)
			temp = temp->next;
		return i;
	};
	T currentValue() {
		return current->element;
	};
	bool isEmpty() {
		return (head->next == NULL);
	};
	bool isInList() {
		return (current!=NULL)&&(current->next!=NULL)
	};
	bool find(const T& elem) {          //从当前位置开始查找
		while (isInList())
			if (current->next->element == elem)
				return 1;
			else current = current->next;
		return 0;
	};
};
