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
