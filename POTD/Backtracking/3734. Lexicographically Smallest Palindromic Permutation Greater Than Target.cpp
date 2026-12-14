class Solution {
private:
string buildPalindrome(string first, char oddChar){
    string second=first;
    reverse(begin(second),end(second));

    if(oddChar!='\0'){
        first+=oddChar;
    }

    return first + second;
}
public:
    string lexPalindromicPermutation(string s, string target) {
        int n = s.length();
        int halfLen = n / 2;

        vector<int> freq(26, 0);

        // first check whether a palindrome could be formed or not
        for (char ch : s) {
            freq[ch - 'a'] += 1;
        }
        char oddChar = '\0' ;
        for (int i = 0; i < 26; i++) {
            if (freq[i] % 2 != 0) {
                if (oddChar != '\0') return "";
                oddChar = 'a' + i;
            }
        }

        // now reducing the freq to create the first half
        for (int i = 0; i < 26; i++) {
            freq[i] = freq[i] / 2;
        }

        // now using the first part logic
        int negCnt = 0;
        for (int idx = 0; idx < halfLen; idx++) {
            freq[target[idx] - 'a'] -=1;
                if (freq[target[idx] - 'a'] == -1) negCnt++;
        }

        if(negCnt==0){
            string candidate=buildPalindrome(target.substr(0,halfLen),oddChar);

            if(candidate>target) return candidate;
        }
        for (int idx = halfLen - 1; idx >= 0; idx--) {
            freq[target[idx] - 'a'] += 1;
            if (freq[target[idx] - 'a'] == 0)
                negCnt--;

            if (negCnt > 0)
                continue;

            for (char ch = target[idx] + 1; ch <= 'z'; ch++) {
                if (freq[ch - 'a'] <= 0)
                    continue;

                freq[ch - 'a']--;

                string firstHalf = target.substr(0, idx);
                firstHalf.push_back(ch);

                for (char rem = 'a'; rem <= 'z'; rem++) {
                    if (freq[rem - 'a'] > 0) {
                        firstHalf.append(freq[rem - 'a'], rem);
                    }
                }

                // the firstHalf contains the distinction point
                return buildPalindrome(firstHalf,oddChar);
            }
        }

        return "";
    }
};
