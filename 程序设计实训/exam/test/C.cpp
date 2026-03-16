#include <iostream>
using namespace std;

string recursion(int n) {
    if (n == 1) { 
        return "1";
    }
    string s = recursion(n - 1); 
    
    string ans = ""; 
    int i = 0;
    while (i < s.size()) { 
        int j = i + 1;
        while (j < s.size() && s[j] == s[i]) { 
            j++;
        }
        ans += to_string(j - i) + s[i]; 
        i = j;
    }
    return ans;
}

int main() {
    int n;
    cin >> n;
    cout << recursion(n) << endl; 
    for (int i = 1; i <= 25; i++) {
        cout << recursion(i) << endl; 
    }
    return 0;
}
