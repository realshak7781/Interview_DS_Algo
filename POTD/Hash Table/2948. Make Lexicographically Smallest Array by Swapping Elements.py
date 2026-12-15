class Solution:
    def lexicographicallySmallestArray(self, nums: List[int], limit: int) -> List[int]:
        n=len(nums)

        new_nums=sorted(nums)

        grpMp=defaultdict(list)
        valGrp=defaultdict(int)

        grp=0
        grpMp[grp].append(new_nums[0])
        valGrp[new_nums[0]]=grp

        for i in range(1,n):
            prev=new_nums[i-1]
            cur=new_nums[i]

            if abs(prev-cur)>limit:
                grp+=1
            grpMp[grp].append(cur)
            valGrp[cur]=grp
        
        res=[0]*n


        for i in range(n-1,-1,-1):
            grpNo=valGrp[nums[i]]
            val=grpMp[grpNo].pop()

            res[i]=val
        

        return res
