#include<iostream>
using namespace std;

//串的定长顺序存储
#define MAX_STRLEN 256
class StringType
{
public:
	char str[MAX_STRLEN];
	int length;

	StringType() :length(0) {};
	StringType(int len, char* ch)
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
	bool StrConcat(StringType& s, const StringType t) //串的拼接,将t拼接在s后面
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
		for (j = 0, k = pos; k <= pos + len - 1; k++, j++)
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

//Brute-Force模式匹配算法

int BF_Matching(StringType s,StringType t,int pos)
//在主串s中从第pos个字符起查找模式串t，
{
	char* p, * q;
	int k, j;
	k = pos - 1;
	j = 0;
	p = s.str + pos - 1;
	q = t.str;
	while (k < s.length && j < t.length)
	{
		if(*p==*q)
		{
			p++;
			q++;
			k++;
			j++;
		}
		else
		{
			k = k - j + 1;
			j = 0;
			p = s.str + k+pos;
			q = t.str;
		}
	}
	if (j == t.length)
		return(k - t.length);
	else return -1;
}

//BF算法时间复杂度O(mn)，空间复杂度O(1)
/*
BF改进:
1.在主串剩余长度小于模式串时停止
2.先匹配最后一个字符
*/
int BF_New(char* s, char* t) 
{
	int i,j=0,start=0;
	int lasts = strlen(s) - 1;
	int lastp = strlen(t) - 1;
	int endmatch = lastp;
	for (i = 0; endmatch <= lasts; endmatch++, start++)
	{
		if (s[endmatch] == t[lastp])
			for (j = 0, i = start; i < lastp && s[i] == t[j]; i++, j++);
		if (j == lastp)
			return start;
	}
	return -1;
}

//KMP算法
//每一趟匹配过程中，出现不匹配时，指示器不回溯，而是利用部分匹配结果，尽可能右滑动，继续比较

//next数组
void cal_next(char* str, int* next, int len)
{
	//初试化
	next[0] = -1; //0之前没有子串，也没有前缀和后缀
	next[1] = 0;  //1之前的子串只有一个字符str[0]，没有前缀和后缀
	
	int k = 0;
	int j = 1;    //从第二个字符开始匹配
	while (j < len - 1)
		//str[k]:前缀
		//str[j]:后缀
	{
		if (k == -1 || str[j] == str[k])
		{
			++k;
			++j;
			next[j] = k;
		}
		else
			k = next[k];
	}
}

#define Max_Strlen 1024
int next[Max_Strlen];
int KMP_index(StringType s,StringType t)
{
	int i = 0, j = 0;
	while ((i < s.length) && (j < t.length))
	{
		if ((j == -1) || (s.str[i] == t.str[j]))
		{
			i++;
			j++;
		}
	}
	if (j >= t.length)
		return (i - t.length);
	else
		return -1;
}