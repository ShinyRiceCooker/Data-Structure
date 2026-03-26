#include<iostream>
using namespace std;
template<typename T>
//顺序表
class linearlist {
private:
	int size;                         //列表大小
	int num;                          //当前元素个数
	int current;                      //当前元素位置
	T* data;                         //存储元素的数组
public:
	linearlist(const int sz) {
		size = sz;
		num = current = 0;
		data = new T[sz];
	};

	~linearlist() {
		delete[] data;
	};

	void insert(const T& item) {           //在当前元素前插入新元素
		if ((num < size) && (current >= 0) && (current <= num)) {
			for (int i = num; i > current; i--)
				data[i] = data[i - 1];
			data[current] = item;
			num++;
		}
		else { cout << "error!"; }
	};
	T remove() {                      //删除当前元素并返回其值
		if (!isEmpty() && isInList()) {//光标在表中（需要删除的元素在表中），且表非空
			T item = data[current];
			for (int i = current; i < num - 1; i++)
				data[i] = data[i + 1];
			num--;
			return item;
		}
		else {
			cout << "remove:error!";
			return data[current];
		}
	};
	void clear() { num = current = 0; } 	                //清空列表(逻辑清空)，data仍然保留
	void setfirst() { current = 0; };				        //置光标为第一个位置
	void previous() { current--; };                            //置光标前移一位置
	void next() { current++; };                                //置光标后移一位置
	void setposition(const int i) { current = i; };		        //置光标为指定位置
	void setvalue(const T& item) { data[current] = item; }; //设置当前元素值
	int length()const { return num; };                      //返回列表长度
	T currentvalue()const { return data[current]; };        //返回当前元素值
	bool isEmpty()const {                                   //判断列表是否为空
		if (num == 0)
			return 1;
		return 0;
	};
	bool isInList()const {                                  //光标是否在表中 
		if (current < num)
			return 1;
		return 0;
	};
	bool find(const T& item) {                                   //从当前位置查找元素
		while (isInList()) {
			if (currentvalue() == item)
				return 1;
			else { next(); }
		}
		return 0;
	};
};

int main() {
	return 0;
}
