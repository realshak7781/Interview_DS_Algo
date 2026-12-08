// sOLVING USING ITERATIVE APPROACH 

class Solution {
public:
    string lexGreaterPermutation(string s, string target) {
        int n=target.length();
        vector<int> freq(26,0);
        for(char ch : s){
            freq[ch-'a']++;
        }

        int negCnt=0;
        for(char ch:target){
            // creating the debt
            freq[ch-'a']--;

            if(freq[ch-'a']==-1) negCnt++;
        }

        string res="";
        for(int idx=n-1;idx>=0;idx--){
            // trying to place  a greater character at the current idx

            freq[target[idx]-'a']++;
            if(freq[target[idx]-'a']==0) negCnt--;

            if(negCnt>0) continue;

            for(char ch = target[idx] + 1; ch <= 'z'; ch++){
                if(freq[ch-'a']<=0) continue;

                freq[ch-'a']-=1;
                // building the result string prefix + ch + sorted others
                string res=target.substr(0,idx);
                res.push_back(ch);
                for(char rem='a';rem<='z';rem++){
                    if(freq[rem-'a']<0) continue;
                    res.append(freq[rem-'a'],rem);
                }
                return res;
            }
        }

        return "";
    }
};






// time : O(N)
// space : O(n)


class Solution {
private:
bool solve(int idx,string &cur,string &res,vector<int>&freq,bool greater,string &target){
    if(idx==target.length()){
        if(greater){
            res=cur;
            return true;
        }
        return false;
    }

    for(char ch='a';ch<='z';ch++){
        if(freq[ch-'a']<=0) continue;

        if(greater==false && ch<target[idx]) continue;

        freq[ch-'a']--;
        cur.push_back(ch);
        bool isGreat= (greater || ch>target[idx]);

        if(solve(idx+1,cur,res,freq,isGreat,target)) return true;

        freq[ch-'a']++;
        cur.pop_back();
    }


    return false;
}
public:
    string lexGreaterPermutation(string s, string target) {
        vector<int> freq(26,0);
        for(char ch : s){
            freq[ch-'a']++;
        }

        string result="";
        string cur="";
        solve(0,cur,result,freq,false,target);

        return result;
    }
};
