#include<iostream>
#include<algorithm>
#include<vector>
#include<cmath>
#include<cctype>
using namespace std;
bool cmp(const string &a, const string &b){
    int pa = a.find('@');
    int pb = b.find('@');
    string ua = a.substr(0,pa);
    string ub = b.substr(0,pb);
    string ha = a.substr(pa+1);
    string hb = b.substr(pb+1);
    if(ha != hb){
        return ha < hb;
    }
    return ua > ub;
}
int main()
{
    int n;
    cin >> n;

    vector<string> email(n);

    for (int i = 0; i < n; i++)
        cin >> email[i];

    sort(email.begin(), email.end(), cmp);

    for (int i = 0; i < n; i++)
        cout << email[i] << endl;

    return 0;
}