class Solution {
public:
    int minDeletion(string s, int k) {
        array<int, 26> freq{};
        for (char c : s) 
            freq[c - 'a']++;
        
        sort(freq.begin(), freq.end());
        return accumulate(freq.begin(), freq.begin() + (26 - k), 0);
    }
};