class Solution {
public:
    int firstMatchingIndex(string s) {
        // int i = 0;
        // int j = s.length()-1;
        // while(i <= j){
        //     if(s[i] == s[j])
        //         return i;
        //     else{
        //         i++;
        //         j--;
        //     }
        // }
        int n = s.length();
        for (int i = 0; i < n; i++)
        {
            if(s[i] == s[n-i-1])
                return i;
        }
        return -1;
    }
};