#include <iostream>
#include <string>
#include <cstdio>
using namespace std;

int main()
{
    string s;
    while (cin >> s)
    {
        size_t dot = s.find('.');
        if (dot == string::npos)
        {
            // 无小数点：int 4字节
            int val = stoi(s);
            unsigned char* p = (unsigned char*)&val;
            // 遍历4个字节
            for (int i = 0; i < 4; ++i)
            {
                // %02hhx：2位小写十六进制，补前导0
                printf("%02hhx ", p[i]);
            }
        }
        else
        {
            // 含小数点：double 8字节
            double val = stod(s);
            unsigned char* p = (unsigned char*)&val;
            // 遍历8个字节
            for (int i = 0; i < 8; ++i)
            {
                printf("%02hhx ", p[i]);
            }
        }
        cout << endl;
    }
    return 0;
}