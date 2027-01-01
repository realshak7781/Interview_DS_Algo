class Solution:
    def distinctSubseqII(self, s: str) -> int:
        n=len(s)
        MOD=10**9+7
        idx=[0]*26
        lastSeen=[0]*(n+1)

        # using 1 based index
        for i,ch in enumerate(s):
            charIdx=ord(ch)-ord('a')
            lastSeen[i+1]=idx[charIdx]
            idx[charIdx]=i+1
        
        dp=[-1]*(n+1)
        def solve(n):
            if n<0:
                return 0
            if n==0:
                return 1
            
            if dp[n]!=-1:
                return dp[n]
            total = (2 * solve(n - 1)) % MOD
            duplicates=solve(lastSeen[n]-1)%MOD

            total=(total-duplicates+MOD)%MOD

            dp[n]=total
            return dp[n]
        

        res=solve(n)
        # -1 to remove empty sub

        if res==0:
            res=MOD
        return res-1
