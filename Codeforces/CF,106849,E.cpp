#include <bits/stdc++.h>
using namespace std;

#define endl '\n'
#define LL long long
#define i128 __int128
const int MAX=1e6+90,LEN=32,G=3,MOD=998244353,INF=2e9;
const LL LINF=9e18;

int n;
int p[MAX],escape[MAX];

void merge(vector<int>& op,vector<int>& a)
{
    if(op.size()<a.size()) swap(op,a);
    for(auto &cur:a)
        op.push_back(cur);
}

vector<int> dfs(int ch,vector<vector<int>>& adj)
{
    vector<int>cur;
    if(adj[ch].empty()) cur.push_back(ch);

    for(auto &to:adj[ch])
    {
        vector<int>nxt=dfs(to,adj);
        merge(cur,nxt);
    }

    if((int)cur.size()>=2&&ch!=1)
    {
        escape[cur.back()]=ch;
        cur.pop_back();
    }

    return cur;
}

void solve()
{
    cin>>n;

    vector<vector<int>>adj(n+1);
    for(int i=2;i<=n;i++)
    {
        cin>>p[i];
        adj[p[i]].push_back(i);
    }

    vector<int>rest=dfs(1,adj);
    escape[rest.back()]=1;rest.pop_back();
    if(rest.size())
    {
        cout<<'*'<<endl;
        return;
    }

    for(int i=1;i<=n;i++)
    {
        if(adj[i].size()) cout<<0<<' ';
        else cout<<escape[i]<<' ';
    }
    cout<<endl;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(nullptr),cout.tie(nullptr);

    int T=1;
    // cin>>T;
    while(T--) solve();

    return 0;
}