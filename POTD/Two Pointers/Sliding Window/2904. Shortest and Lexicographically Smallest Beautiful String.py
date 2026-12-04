# approach 2 : using sliding window : O(n)
class Solution:
    def shortestBeautifulSubstring(self, s: str, k: int) -> str:
        n = len(s)
        oneCnt = [0] * n
        oneCnt[0] = 1 if s[0] == '1' else 0

        for i in range(1, n):
            oneCnt[i] = oneCnt[i - 1] + int(s[i])

        res = ""

        left=0
        for right in range(0,n):
            if oneCnt[right]<k:
                continue
            
            val=oneCnt[right]-k

            while left<right and oneCnt[left]<=val:
                left+=1
            
            resSub=s[left:right+1]

            if res == "" or len(resSub) < len(res) or (len(resSub) == len(res) and resSub < res):
                res = resSub
            
        
        return res


# approach 1 : O(n*n) aproach using two pointer
class Solution:
    def shortestBeautifulSubstring(self, s: str, k: int) -> str:
        n = len(s)
        oneCnt = [0] * n
        oneCnt[0] = 1 if s[0] == '1' else 0

        for i in range(1, n):
            oneCnt[i] = oneCnt[i - 1] + int(s[i])

        res = ""

        for j in range(n):
            if oneCnt[j] < k:
                continue

            val = oneCnt[j] - k
            m = j
            while m >= 0 and oneCnt[m] > val:
                m -= 1

            resSub = s[m + 1 : j + 1]

            if res == "" or len(resSub) < len(res) or (len(resSub) == len(res) and resSub < res):
                res = resSub

        return res
