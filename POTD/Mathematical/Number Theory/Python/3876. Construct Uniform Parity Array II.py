

# time : O(n)
# space : O(1)

class Solution:
    def uniformArray(self, nums1: list[int]) -> bool:
        n=len(nums1)

        minOdd=float('inf')
        for i in range(n):
            if nums1[i]&1:
                minOdd=min(minOdd,nums1[i])

        possible=True

        # try to make everytghing odd
        # if u encounter even: check odd so far if its less than current even good
        # because : even-odd=odd
        # odd-odd=even
        for i in range(n):
            val=nums1[i]

            if val&1:
                continue
            else:
                if minOdd>val:
                    possible=False
                    break
        
        if possible:
            return  True
        
        possible=True

        for i in range(n):
            val=nums1[i]

            if val%2==0:
                continue
            else:
                if minOdd>=val:
                    possible=False
                    break
        
        return possible



# time : O(n)
# space : o(n)
class Solution:
    def uniformArray(self, nums1: list[int]) -> bool:
        n=len(nums1)

        pref_odd=[float('inf')]*n
        suff_odd=[float('inf')]*n

        minOdd=float('inf')
        for i in range(n):
            pref_odd[i]=minOdd
            if nums1[i]&1:
                minOdd=min(minOdd,nums1[i])
                pref_odd[i]=minOdd
        
        minOdd=float('inf')
        for i in range(n-1,-1,-1):
            suff_odd[i]=minOdd
            if nums1[i]&1:
                minOdd=min(minOdd,nums1[i])
                suff_odd[i]=minOdd

        possible=True

        # try to make everytghing odd
        # if u encounter even: check odd so far if its less than current even good
        # because : even-odd=odd
        # odd-odd=even
        for i in range(n):
            val=nums1[i]

            if val&1:
                continue
            else:
                min_odd=min(pref_odd[i],suff_odd[i])
                if min_odd>=val:
                    possible=False
                    break
        
        if possible:
            return  True
        
        possible=True

        for i in range(n):
            val=nums1[i]

            if val%2==0:
                continue
            else:
                min_odd=min(pref_odd[i],suff_odd[i])
                if min_odd>=val:
                    possible=False
                    break
        
        return possible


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
