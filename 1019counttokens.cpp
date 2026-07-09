#include <iostream>
#include <string>
using namespace std;
int main()
{
    int T;
    cin >> T;
    cin.ignore();
    for(int i = 0; i < T; i++){
        string line;
        getline(cin,line);
        int upper = 0, lower = 0, space = 0, digit = 0, other = 0;
        for (char ch : line) {
            if (ch >= 'A' && ch <= 'Z') {
                upper++;
            } else if (ch >= 'a' && ch <= 'z') {
                lower++;
            }else if(ch == ' '){
                space ++;
                
            }else if(ch >= '0'&&ch <= '9'){
                digit++;
            }else{other ++;}
        }
        cout << "case #" << i << ":" << endl;
        cout << upper << " " << lower << " " << space << " " << digit << " " << other << endl;    
    }
    return 0;
}