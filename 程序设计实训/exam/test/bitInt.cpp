#include <iostream>
#include <cstring>
#include <algorithm>

using namespace std;

const int L = 1000;


string add(string a, string b) {
    string ans;
    int na[L] = {0}, nb[L] = {0};
    int la = a.size(), lb = b.size();
    for (int i = 0; i < la; i++) 
        na[la - 1 - i] = a[i] - '0';
    for (int i = 0; i < lb; i++) 
        nb[lb - 1 - i] = b[i] - '0';
    int lmax = la > lb ? la : lb;
    for (int i = 0; i < lmax; i++) 
        na[i] += nb[i], na[i+1] += na[i] / 10, na[i] %= 10;
    if (na[lmax]) lmax++;
    for (int i = lmax - 1; i >= 0; i--) 
        ans += na[i] + '0';
    return ans;
}

string mul(string a, string b) {
    string s;
    int na[L], nb[L], nc[L], La = a.size(), Lb = b.size();
    fill(na, na + L, 0);
    fill(nb, nb + L, 0);
    fill(nc, nc + L, 0);
    for (int i = La - 1; i >= 0; i--) {
        na[La - i] = a[i] - '0';
    }
    for (int i = Lb - 1; i >= 0; i--) {
        nb[Lb - i] = b[i] - '0';
    }
    for (int i = 1; i <= La; i++) {
        for (int j = 1; j <= Lb; j++) {
            nc[i + j - 1] += na[i] * nb[j];
        }
    }
    for (int i = 1; i <= La + Lb; i++) {
        nc[i + 1] += nc[i] / 10, nc[i] %= 10;
    }
    if (nc[La + Lb]) {
        s += nc[La + Lb] + '0';
    }
    for (int i = La + Lb - 1; i >= 1; i--) {
        s += nc[i] + '0';
    }
    
    while (s[0] == '0') s = s.substr(1);
    if (!s.size()) s = "0";
    return s;
}

string sub(string a, string b) {
    string ans;
    int na[L]={0},nb[L]={0};
    int la=a.size(),lb=b.size();
    for(int i=0;i<la;i++)
        na[la-1-i]=a[i]-'0';
    for(int i=0;i<lb;i++)
        nb[lb-1-i]=b[i]-'0';
    int lmax=la>lb?la:lb;
    for(int i=0;i<lmax;i++) {
        na[i]-=nb[i];
        if(na[i]<0) na[i]+=10,na[i+1]--;
    }
    while(!na[--lmax]&&lmax>0);
    lmax++;
    for(int i=lmax-1;i>=0;i--)
        ans+=na[i]+'0';
    return ans;
}

int main() {
    int n;
    cin >> n;
    string res = "0";
    string factorial = "1";
    for (int i = 1; i < n + 1; i++) {
        string tmp = to_string(i);
        factorial = mul(factorial, tmp);
        res = add(res, factorial);
    }
    cout << res << endl;
}

