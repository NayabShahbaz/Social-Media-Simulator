#pragma once
#include<iostream>
#include<fstream>
using namespace std;

class Helper {
public:
	static int StringLength(const char* str)
	{
		int length = 0;
		for (int i = 0; str[i] != 0; i++)
		{
			length++;
		}

		return length;

	}

	static void StringCopy(char* dest, const char* src)
	{
		int i;
		for (i = 0; src[i] != 0; i++)
		{
			dest[i] = src[i];
		}
		dest[i] = 0;
	}

	static char* GetStringFromBuffer(const char* buffer)
	{
		int len1 = StringLength(buffer);//aiza
		char* str = new char[len1 + 1];

		StringCopy(str, buffer);

		return str;
	}

	
};