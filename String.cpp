#include<iostream>
using namespace std;

//串：零个或多个字符组成的有序序列。
//串值：双引号括起来的字符序列
//串长：包含字符个数
//子串：串中任意连续字符组成的子序列
//子串的序号：子串在主串中首次出现时，该子串首字符对应在主串中的序号
/*空串是任意串的子串，任意串是自身的子串*/

//串的定长顺序存储
#define MAX_STRLEN 256
class StringType
{
public:
	char str[MAX_STRLEN];
	int length;

	StringType():length(0) {};
	StringType(int len,char* ch)
	{
		if (ch == nullptr) {
			length = 0;
			str[0] = '\0';
		}
		else {
			// 限制长度，防止溢出
			if (len > MAX_STRLEN - 1) {
				len = MAX_STRLEN - 1;
			}
			length = len;
			for (int i = 0; i < len; i++) {
				str[i] = ch[i];
			}
			str[length] = '\0';
		}
	}
	~StringType() {};
	bool StrConcat(StringType& s,const StringType t) //串的拼接,将t拼接在s后面
	{
		int i, j;
		if ((s.length + t.length) > MAX_STRLEN)
			return 0;
		for (i = 0; i < t.length; i++)
			s.str[s.length + i] = t.str[i];
		s.length = s.length + t.length;
		s.str[s.length] = '\0';
		return 1;
	}

	bool SubString(StringType s, int pos, int len, StringType& sub)//求子串
	{
		int k, j;
		if (pos<0 || pos>s.length || len<0 || len>(s.length - pos + 1))
			return 0;
		sub.length = len;
		for (j = 0,k=pos; k <= pos + len - 1; k++, j++)
			sub.str[j] = s.str[k];
		sub.str[j] = '\0';
		return 1;
	}

	bool insertString(StringType t1, StringType t2, int i, StringType& S)//插入串
	{
		StringType temp;
		if (i<0 || i>t1.length)
			return 0;
		if (!t1.length)
			StrConcat(t1, t2);
		else if (t2.length)
		{
			SubString(t1, 0, i, S);
			SubString(t1, i, t1.length - i, temp);
			StrConcat(S, t2);
			StrConcat(S, temp);
		}
		return 1;
	}
};

//串的堆分配存储
//动态分配空间，不定长


class HString
{
public:
    int length;
    char* ch;

    // 默认构造函数
    HString() : length(0), ch(nullptr) {}

    // 带长度参数的构造函数
    HString(int len) : length(len) {
        if (len > 0) {
            ch = new char[length + 1]; // 多分配1个用于存放'\0'
            memset(ch, 0, length + 1);
        }
        else {
            ch = nullptr;
        }
    }

    // 从C字符串构造
    HString(const char* str) {
        if (str) {
            length = strlen(str);
            ch = new char[length + 1];
            strcpy(ch, str);
        }
        else {
            length = 0;
            ch = nullptr;
        }
    }

    // 拷贝构造函数
    HString(const HString& other) {
        length = other.length;
        if (other.ch && length > 0) 
        {
            ch = new char[length + 1];
            strcpy(ch, other.ch);
        }
        else 
        {
            ch = nullptr;
        }
    }

    // 析构函数
    ~HString() {
        clear();
    }

    // 清除字符串内容
    void clear() {
        if (ch) {
            delete[] ch;
            ch = nullptr;
        }
        length = 0;
    }

    // 赋值操作符
    HString& operator=(const HString& other) {
        if (this != &other)
        {
            clear();
            length = other.length;
            if (other.ch && length > 0) 
            {
                ch = new char[length + 1];
                strcpy(ch, other.ch);
            }
        }
        return *this;
    }

    // 连接函数（不修改源字符串）
    bool HStrConcat(const HString& s1, const HString& s2) {
        // 清理当前字符串
        clear();

        // 计算总长度
        length = s1.length + s2.length;

        // 分配内存
        ch = new char[length + 1];
        if (!ch) return false;

        // 复制s1
        if (s1.length > 0 && s1.ch) {
            strncpy(ch, s1.ch, s1.length);
        }

        // 复制s2
        if (s2.length > 0 && s2.ch) {
            strncpy(ch + s1.length, s2.ch, s2.length);
        }

        // 添加字符串结束符
        ch[length] = '\0';
        return true;
    }

    // 连接函数（重载版本）
    bool HStrConcat(const HString& s2) {
        int newLength = length + s2.length;
        char* newStr = new char[newLength + 1];
        if (!newStr) return false;

        // 复制原内容
        if (length > 0 && ch) {
            strncpy(newStr, ch, length);
        }

        // 复制s2内容
        if (s2.length > 0 && s2.ch) {
            strncpy(newStr + length, s2.ch, s2.length);
        }

        // 释放旧内存，更新指针和长度
        delete[] ch;
        ch = newStr;
        length = newLength;
        ch[length] = '\0';
        return true;
    }

    // 获取C风格字符串
    const char* c_str() const {
        return ch ? ch : "";
    }

    // 获取长度
    int getLength() const {
        return length;
    }

    // 判断是否为空
    bool isEmpty() const {
        return length == 0 || ch == nullptr;
    }

    // 打印字符串
    void print() const {
        if (ch) {
            cout << ch;
        }
    }

    // 赋值函数
    bool assign(const char* str) {
        clear();
        if (str) {
            length = strlen(str);
            ch = new char[length + 1];
            if (!ch) return false;
            strcpy(ch, str);
            return true;
        }
        return true; // 空字符串是合法的
    }

    // 子串函数
    HString substring(int pos, int len) const {
        if (pos < 0 || pos >= length || len <= 0) {
            return HString();
        }

        if (len > length - pos) {
            len = length - pos;
        }

        HString result(len);
        if (result.ch) {
            strncpy(result.ch, ch + pos, len);
            result.ch[len] = '\0';
        }
        return result;
    }

    // 比较函数
    int compare(const HString& other) const {
        if (!ch && !other.ch) return 0;
        if (!ch) return -1;
        if (!other.ch) return 1;
        return strcmp(ch, other.ch);
    }

    // 查找函数
    int find(const HString& pattern) const {
        if (!ch || !pattern.ch || pattern.length == 0 || pattern.length > length) {
            return -1;
        }

        for (int i = 0; i <= length - pattern.length; i++) {
            int j;
            for (j = 0; j < pattern.length; j++) {
                if (ch[i + j] != pattern.ch[j]) {
                    break;
                }
            }
            if (j == pattern.length) {
                return i; // 找到匹配
            }
        }
        return -1; // 未找到
    }
};




//串的链式存储
//块结点类的定义
#define CHUNK_SIZE 4
class Chunk
{
	char data[CHUNK_SIZE];//块链结构，一个结点储存多个字符，减少空间浪费
	Chunk* next;
};
class Blstring
{


};

