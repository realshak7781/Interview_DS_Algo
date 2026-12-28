// time : O(m*n*Energy*2^L)
// space : O(m*n*Energy*2^L)

struct Node{
    int i;
    int j;
    int e;
    int steps;
    int lt_mask;
};
class Solution {
public:
    int minMoves(vector<string>& classroom, int energy) {
        int m=classroom.size();
        int n=classroom[0].length();

        unordered_map<int,unordered_map<int,int>> bitPos;
        vector<pair<int, int>> dirs = {{0, 1}, {0, -1}, {1, 0}, {-1, 0}};

        int sx=0;
        int sy=0;
        int total_litters=0;
        int btPos=0;
        for(int i=0;i<m;i++){
            for(int j=0;j<n;j++){
                if(classroom[i][j]=='S'){
                    sx=i;
                    sy=j;
                }
                else if(classroom[i][j]=='L'){
                    bitPos[i][j]=btPos;
                    btPos+=1;
                    total_litters++;
                }
            }
        }

        int finalMask=(1<<total_litters)-1;
        queue<Node> q;
        q.push({sx,sy,energy,0,0});
        bool seen[m][n][51][finalMask+1];
        memset(seen,false,sizeof(seen));
        seen[sx][sy][energy][0]=true;

        while(!q.empty()){
            auto [i,j,cur_e,steps,cur_mask]=q.front();
            q.pop();

            if(cur_mask==finalMask) return steps;
            if(cur_e==0) continue;

            for(auto [di,dj]:dirs){
                int ni=i+di;
                int nj=j+dj;

                if(ni<0 || ni>=m || nj<0 || nj>=n) continue;
                if(classroom[ni][nj]=='X') continue;
                int ne=(classroom[ni][nj]=='R') ?energy : cur_e-1;

                int next_mask=cur_mask;
                if(classroom[ni][nj]=='L'){
                    int btPos=bitPos[ni][nj];
                    // already counted L;
                    next_mask=cur_mask | (1<<btPos);
                }

                if (seen[ni][nj][ne][next_mask]) continue;
                seen[ni][nj][ne][next_mask] = true;
                q.push({ni,nj,ne,steps+1,next_mask});
               
        }
    }

     return -1;

    }
};
