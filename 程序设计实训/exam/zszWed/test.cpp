#include <iostream>
#include <set>
#include <algorithm>

using namespace std;
#define ll long long
const ll mxn=1e5+10;
set<int> S;
ll n,c,d;
ll a[mxn];
void solve(){
    S.clear();
    cin>>n>>c>>d;
    for(int i=1;i<=n;i++) cin>>a[i];
    sort(a+1,a+1+n);
    ll ans=1e9;
    if(a[1]==1) ans=(n-1)*c;
    else ans=n*c+d;
    ll res;
    for(int i=1;i<=n;i++){
        S.insert(a[i]);
        res=(n-S.size())*c+(a[i]-S.size())*d;
        ans=min(ans,res);
    }
    cout<<ans<<'\n';
}
int main(){
    int t=1;cin>>t;
    while(t--)solve();
    return 0;
}
