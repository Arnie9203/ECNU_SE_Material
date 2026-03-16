#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;
const int N = 9;
int queen[N];
bool used[N];
bool zuoduijiao[2 * N - 1], youduijiao[2 * N - 1];
vector<string> ans;
void search(int row) {
    if (row==N) {
        string s;
        for (int i=0;i<N; i++) {
            s.push_back(queen[i]+'1');
        }
        ans.push_back(s);
        return;
    }

    for (int col = 0; col < N; col++) {
        if (!used[col] && !zuoduijiao[row+col]&&!youduijiao[row-col+N-1]) {
            queen[row]=col;
            used[col]=true;
            zuoduijiao[row+col]=true;
            youduijiao[row-col+N-1]=true;
            search(row+1);
            used[col]=false;
            zuoduijiao[row+col]= false;
            youduijiao[row-col+N-1] = false;
        }
    }
}

int main() {
    search(0);
    sort(ans.begin(), ans.end());
    int T;
    cin >> T;
    while(T--){
        int b;
        cin>>b;
        cout<<ans[b-1]<<endl;
    }
    return 0;
}
