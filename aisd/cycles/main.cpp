#include <iostream>
#include <string>
#include <vector>
#include <queue>
using namespace std;

int main(){
    int lines;
    cin >> lines;

    for(int i = 0; i < lines; i++){
        int n;
        string number;
        cin >> n >> number;

        vector<vector<int>> adj(n, vector<int>(n));
        bool isCycle = true;

        for(int r = 0; r < n; r++){
            int deg = 0;
            for(int c = 0; c < n; c++){
                adj[r][c] = number[r * n + c] - '0';
                deg += adj[r][c];
            }
            if(deg != 2) isCycle = false;
        }

        for(int r = 0; r < n && isCycle; r++){
            if(adj[r][r] != 0) isCycle = false;
            for(int c = 0; c < n && isCycle; c++)
                if(adj[r][c] != adj[c][r]) isCycle = false;
        }

        if(isCycle){
            vector<bool> visited(n, false);
            queue<int> q;
            q.push(0);
            visited[0] = true;
            int cnt = 1;
            while(!q.empty()){
                int u = q.front(); q.pop();
                for(int v = 0; v < n; v++){
                    if(adj[u][v] && !visited[v]){
                        visited[v] = true;
                        cnt++;
                        q.push(v);
                    }
                }
            }
            if(cnt != n) isCycle = false;
        }

        cout << (isCycle ? 1 : 0) << "\n";
    }

    return 0;
}