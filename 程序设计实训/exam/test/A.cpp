#include <iostream>
using namespace std;

int main() {
    string s;
    cin >> s;
    int i = 0;
    int j = s.size() - 1;
    while (i < j) {
        if (s[i] != s[j]) {
            cout << s << " is not a palindrome number." << endl;
            return 0;
        }
        i++;
        j--;
    }
    cout << s << " is a palindrome number." << endl;
}