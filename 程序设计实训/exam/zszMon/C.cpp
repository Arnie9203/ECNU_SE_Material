#include <iostream>
#include <queue>
#include <cstring>

using namespace std;

const int MAX_N = 100, MAX_M = 100;

int dx[] = {0,0,1,-1};
int dy[] = {1,-1,0, 0};

int n, m; 
char maze[MAX_N][MAX_M + 1]; 
int sx, sy; 
int tx, ty; 

int d[MAX_N][MAX_M]; 

struct State {
    int x, y, step;
};

int bfs() {
    queue<State> que;
    memset(d,-1,sizeof(d)); 
    que.push({sx,sy,0}); 
    d[sx][sy]=0;

    while(!que.empty()) {
        State s=que.front(); 
        que.pop();

        if (s.x==tx&&s.y==ty) return s.step; 

        for (int i=0;i < 4;i++) { 
            int nx= s.x+dx[i];
            int ny = s.y+dy[i];

            if (nx>=0&&nx<n&&ny>=0&&ny<m&&maze[nx][ny]!='@'&&d[nx][ny]==-1) {
                que.push({nx,ny,s.step+1});
                d[nx][ny]= s.step+1;
            }
        }
    }

    return -1; 
}

int main() {
    int t;
    cin>>t;

    for (int i = 0; i < t; i++) {
        cin>>n>>m>>sx>>sy>>tx>>ty;

        for (int j= 0;j<n;j++) {
            for (int k=0;k<m;k++) {
                cin>>maze[j][k];
            }
        }

        int ans=bfs();

        cout<<"case #"<<i<< ":"<<endl;
        if (ans == -1) cout<<"NO!"<<endl;
        else cout<<ans<<endl;
    }

    return 0;
}
