#include<bits/stdc++.h>
using namespace std;
#define int long long
constexpr int MAXN=200005;
unordered_map<int,int> mp;
int sum;
bool check(int mid){
    if(mp[mid]>0) return true;
    int s=1;
    int curr_zero=mp[0];
    for(int i=mid-1;i>0;i--){
        if(mp[i]>=s){
            curr_zero+=mp[i]-s;
        }
        else{
            s+=s-mp[i];
        }
        if(s>sum) return false;
    }
    if(curr_zero>=s) return true;
    else return false;
}
int n;
void solve(){
    cin>>n;
    sum=0;
    mp.clear();
    int l=0,r=1e9;
    for(int i=1;i<=n;i++){
        int x,y;
        cin>>x>>y;
        mp[x]=y;
        l=max(x,l);
        sum+=y;
    }
    int ans=l;
    while(l<=r){
        int mid=(l+r)>>1;
        if(check(mid)){
            l=mid+1;
            ans=mid;
        }
        else r=mid-1;
    }
    cout<<ans<<'\n';
    return;
}
signed main(){
    ios::sync_with_stdio(false);
    cin.tie(0);
    int t;
    cin>>t;
    while(t--) solve();
    return 0;
}
