#include<bits/stdc++.h>
using namespace std;
#define int long long
constexpr int MAXN=100005;
struct node{
    int a,b,c,id,tim;
    bool operator<(const node&other) const{
        if(a!=other.a) return a<other.a;
        return id<other.id;
    }
}event[MAXN<<1],tmp[MAXN<<1];
vector<int> all_y;
int get_idx(int x){
    return lower_bound(all_y.begin(),all_y.end(),x)-all_y.begin()+1;
}
vector<int> tree;
int limit;
int n,t;
int lowbit(int x){
    return x&-x;
}
void add(int x,int val){
    for(;x<=limit;x+=lowbit(x)) tree[x]+=val;
    return;
}
int query(int x){
    int res=0;
    for(;x>0;x-=lowbit(x)) res+=tree[x];
    return res;
}
int ans;
void cdq(int l,int r){
    if(l>=r) return;
    int mid=(l+r)>>1;
    cdq(l,mid);
    cdq(mid+1,r);
    int p=l;
    for(int i=mid+1;i<=r;i++){
        if(event[i].id!=0) continue;
        while(p<=mid && event[p].tim<=event[i].tim-t){
            add(event[p].b,event[p].id);
            p++;
        }
        ans+=query(event[i].c-1)-query(event[i].b);
    }
    for(int k=l;k<p;k++){
        if(event[k].id!=0) add(event[k].b,-event[k].id);
    }
    p=mid;
    for(int i=r;i>=mid+1;i--){
        if(event[i].id!=0) continue;
        while(p>=l && event[p].tim>=event[i].tim+t){
            if(event[p].id!=0) add(event[p].b,event[p].id);
            p--;
        }
        ans+=query(event[i].c-1)-query(event[i].b);
    }
    for(int k=mid;k>p;k--){
        if(event[k].id!=0) add(event[k].b,-event[k].id);
    }
    int i=l,j=mid+1,k=l;
    while(i<=mid && j<=r){
        if(event[i].tim<=event[j].tim) tmp[k++]=event[i++];
        else tmp[k++]=event[j++];
    }
    while(i<=mid) tmp[k++]=event[i++];
    while(j<=r) tmp[k++]=event[j++];
    for(int u=l;u<=r;u++) event[u]=tmp[u];
    return;
}
signed main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> t;
    int px, py;
    cin >> px >> py;
    all_y.push_back(py);
    int cnt = 0;
    for (int i = 1; i <= n - 1; i++) {
        int cx, cy;
        cin >> cx >> cy;
        all_y.push_back(cy);
        if (px == cx && py == cy) continue;
        if (py == cy) {
            int x1 = min(px, cx), x2 = max(px, cx);
            event[++cnt] = {x1, py, 0, 1, i};
            event[++cnt] = {x2, py, 0, -1, i};
        } else {
            int y1 = min(py, cy), y2 = max(py, cy);
            event[++cnt] = {px, y1, y2, 0, i};
        }
        px = cx, py = cy;
    }

    sort(all_y.begin(), all_y.end());
    all_y.erase(unique(all_y.begin(), all_y.end()), all_y.end());
    limit = all_y.size();
    tree.assign(limit + 1, 0);
    for (int i = 1; i <= cnt; i++) {
        event[i].b = get_idx(event[i].b);
        if (event[i].id == 0) {
            event[i].c = get_idx(event[i].c);
        }
    }
    sort(event + 1, event + cnt + 1);
    cdq(1, cnt);
    cout << ans << '\n';
    return 0;
}
