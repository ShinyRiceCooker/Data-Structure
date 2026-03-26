#include<iostream>
using namespace std;
//双向链表结点
template<typename T>
class link {
public:
	T element;
	link* next;
	link* previous;
	link(T& elem, link* nextp = NULL, link* prevp = NULL) {
		element = elem;
		next = nextp;
		previous = prevp;
	};
	link(link* nextp = NULL, link* prevp = NULL) {
		next = nextp;
		previous = prevp;
	}
	~link() {};
};

//双相链表类
//可以快速获取前驱节点

//插入:1.link* new_node=new link(16,current->next,current)
//     2.current->next=new_node
//     3.current->next->next->previous=current->next

/*完整插入代码：
insert(T& item){
current->next=new link(item,current->next,current);
if(current->next->next!=NULL)
current->next->next->previous=current->next;
}*/

/*删除：
T temp=current->next->element;
link *ltemp =current->next;
if(ltemp->next!=NULL)
ltemp->next->previous=current;
current->next=ltemp->next;
delete ltemp;
return temp;
*/