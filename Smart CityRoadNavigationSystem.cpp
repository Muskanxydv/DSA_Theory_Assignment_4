#include <bits/stdc++.h>
using namespace std;

struct Node {
    int id;
    string name;
    string zone;
};

struct AVL {
    string key;
    AVL* left;
    AVL* right;
    int height;
    AVL(string k):key(k),left(NULL),right(NULL),height(1){}
};

int h(AVL* n){ return n?n->height:0; }
AVL* rotateRight(AVL* y){
    AVL* x=y->left; AVL* T=x->right; x->right=y; y->left=T;
    y->height=max(h(y->left),h(y->right))+1;
    x->height=max(h(x->left),h(x->right))+1;
    return x;
}
AVL* rotateLeft(AVL* x){
    AVL* y=x->right; AVL* T=y->left; y->left=x; x->right=T;
    x->height=max(h(x->left),h(x->right))+1;
    y->height=max(h(y->left),h(y->right))+1;
    return y;
}
AVL* insertAVL(AVL* root,string k){
    if(!root)return new AVL(k);
    if(k<root->key)root->left=insertAVL(root->left,k);
    else if(k>root->key)root->right=insertAVL(root->right,k);
    root->height=max(h(root->left),h(root->right))+1;
    int balance=h(root->left)-h(root->right);
    if(balance>1 && k<root->left->key)return rotateRight(root);
    if(balance<-1 && k>root->right->key)return rotateLeft(root);
    if(balance>1 && k>root->left->key){root->left=rotateLeft(root->left);return rotateRight(root);}
    if(balance<-1 && k<root->right->key){root->right=rotateRight(root->right);return rotateLeft(root);}
    return root;
}

class SmartCity {
public:
    map<int, vector<pair<int,int>>> graph;
    vector<Node> nodes;
    AVL* zoneTree=NULL;
    int n;

    SmartCity(int x){ n=x; }

    void addNode(int id,string name,string zone){
        nodes.push_back({id,name,zone});
        zoneTree=insertAVL(zoneTree,zone);
    }

    void addRoad(int u,int v,int w){
        graph[u].push_back({v,w});
    }

    vector<int> dijkstra(int start,int end){
        vector<int> dist(n,1e9),prev(n,-1);
        dist[start]=0;
        priority_queue<pair<int,int>,vector<pair<int,int>>,greater<pair<int,int>>> pq;
        pq.push({0,start});
        while(!pq.empty()){
            auto [d,u]=pq.top(); pq.pop();
            if(u==end)break;
            for(auto &x:graph[u]){
                int v=x.first,w=x.second;
                if(dist[u]+w<dist[v]){
                    dist[v]=dist[u]+w;
                    prev[v]=u;
                    pq.push({dist[v],v});
                }
            }
        }
        vector<int> path;
        for(int v=end;v!=-1;v=prev[v])path.push_back(v);
        reverse(path.begin(),path.end());
        return path;
    }

    vector<int> topoSort(){
        map<int,int> indeg;
        for(auto &p:graph)for(auto &e:p.second)indeg[e.first]++;
        queue<int> q;
        for(int i=0;i<n;i++)if(indeg[i]==0)q.push(i);
        vector<int> order;
        while(!q.empty()){
            int u=q.front(); q.pop();
            order.push_back(u);
            for(auto &e:graph[u]){
                indeg[e.first]--;
                if(indeg[e.first]==0)q.push(e.first);
            }
        }
        return order;
    }

    int findSet(int v,vector<int>&parent){
        if(v==parent[v])return v;
        return parent[v]=findSet(parent[v],parent);
    }

    void unionSet(int a,int b,vector<int>&parent,vector<int>&rank){
        a=findSet(a,parent);
        b=findSet(b,parent);
        if(a!=b){
            if(rank[a]<rank[b])swap(a,b);
            parent[b]=a;
            if(rank[a]==rank[b])rank[a]++;
        }
    }

    int kruskal(){
        vector<tuple<int,int,int>> edges;
        for(auto &p:graph)for(auto &x:p.second)edges.push_back({x.second,p.first,x.first});
        sort(edges.begin(),edges.end());
        vector<int> parent(n),rank(n);
        for(int i=0;i<n;i++)parent[i]=i;
        int cost=0;
        for(auto &e:edges){
            int w,u,v;
            tie(w,u,v)=e;
            if(findSet(u,parent)!=findSet(v,parent)){
                cost+=w;
                unionSet(u,v,parent,rank);
            }
        }
        return cost;
    }
};

int main(){
    cout<<"2401840002 Muskan\n";
    SmartCity sc(6);
    sc.addNode(0,"A","Residential");
    sc.addNode(1,"B","Industrial");
    sc.addNode(2,"C","Commercial");
    sc.addNode(3,"D","Park");
    sc.addNode(4,"E","Tech");
    sc.addNode(5,"F","Market");

    sc.addRoad(0,1,4);
    sc.addRoad(0,2,2);
    sc.addRoad(1,3,6);
    sc.addRoad(2,3,3);
    sc.addRoad(3,4,5);
    sc.addRoad(4,5,1);

    vector<int> path=sc.dijkstra(0,5);
    for(int x:path)cout<<x<<" ";
    cout<<"\n";

    vector<int> order=sc.topoSort();
    for(int x:order)cout<<x<<" ";
    cout<<"\n";

    cout<<sc.kruskal()<<"\n";
}
