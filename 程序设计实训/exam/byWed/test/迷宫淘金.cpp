#include <iostream>
#include <stdio.h>
#include <string.h>
#include <math.h>

int price[501][501], height[501][501];
int dp[501][501];
bool reachable[501][501];

using namespace std;

int main() {
    int n, m;
    cin >> n >> m;
    memset(price, 0, sizeof(price));
    memset(height, 0, sizeof(height));
    memset(dp, 0, sizeof(dp));
    for (int i = 0; i < 501; i++) {
        for (int j = 0; j < 501; j++) {
            reachable[i][j] = false;
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> price[i][j];
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            cin >> height[i][j];
        }
    }

    dp[0][0] = price[0][0];
    for (int i = 1; i < m; i++) {
        int tmp = dp[0][i - 1] - abs(height[0][i - 1] - height[0][i]);
        if (tmp < 0) {
            break;
        } else {
            reachable[0][i] = true;
            dp[0][i] = price[0][i] + tmp;
        }
    }

    for (int i = 1; i < n; i++) {
        int tmp = dp[i - 1][0] - abs(height[i - 1][0] - height[i][0]);
        if (tmp < 0) {
            break;
        } else {
            reachable[i][0] = true;
            dp[i][0] = price[i][0] + tmp;
        }
    }

    for (int i = 1; i < n; i++) {
        for (int j = 1; j < n; j++) {
            if (reachable[i - 1][j] == false && reachable[i][j - 1] == false) {
                break;
            } else {
                int tmp_value = 0, tmp_diff = 0;
                bool flag = false;
                if (reachable[i - 1][j] != false) {
                    tmp_diff = dp[i - 1][j] - abs(height[i - 1][j] - height[i][j]);
                    if (tmp_diff >= 0) {
                        flag = true;
                        tmp_value = price[i][j] + tmp_diff;
                    }
                }
                if (reachable[i][j - 1] != false) {
                    tmp_diff = dp[i][j - 1] - abs(height[i][j - 1] - height[i][j]);
                    if (tmp_diff >= 0) {
                        flag = true;
                        tmp_value = max(tmp_value, (price[i][j] + tmp_diff));
                    }
                }
                if (flag == false) {
                    reachable[i][j] = false;
                } else {
                    reachable[i][j] = true;
                    dp[i][j] = tmp_value;
                }
            }
        }
    }

    if (reachable[n - 1][m - 1] == false) {
        cout << "No" << endl;
    } else {
        cout << "Yes" << endl;
        cout << dp[n - 1][m - 1] << endl;
    }
}