#include <iostream>
#include <string>
#include <stdlib.h>

using namespace std;

int main() {
    int n;
    cin >> n;
    int sum = 0;
    string type, name;
    while (n--) {
        int num = 0;
        cin >> type >> name;
        if (name.size() == 1) {
            num = 1;
        } else {
            //将字符串type去掉首尾两个字符转化为整数
            for (int i = 2; i < name.size() - 1; i++) {
                num += (name[i] - '0') * pow(10, name.size() - 2 - i);
            }
        }

        if (type == "char") {
            sum += num * 1;
        } else if (type == "short") {
            sum += num * 2;
        } else if (type == "float" || type == "int") {
            sum += num * 4;
        } else {
            sum += num * 8;
        }
    }
    cout << sum;
}