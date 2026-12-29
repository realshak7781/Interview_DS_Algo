
# time : O(nlogn)
# space : O(1)
class Solution:
    def uniformArray(self, nums1: list[int]) -> bool:
        n=len(nums1)

        nums1.sort()
        min_odd=float('inf')
        possible=True

        # try to make everytghing odd
        # if u encounter even: check odd so far if its less than current even good
        # because : even-odd=odd
        # odd-odd=even
        for i in range(n):
            val=nums1[i]

            if val&1:
                min_odd=min(min_odd,val)
                continue
            else:
                if min_odd>val:
                    possible=False
                    break
        
        if possible:
            return  True
        
        possible=True
        min_odd=float('inf')

        for i in range(n):
            val=nums1[i]

            if val%2==0:
                continue
            else:
                if min_odd>val:
                    possible=False
                    break
        
        return possible
