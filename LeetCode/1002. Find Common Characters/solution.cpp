/*

1002. Find Common Characters

Given a string array words, return an array of all characters that show up in all strings within the words (including duplicates). You may return the answer in any order.

Example 1:

Input: words = ["bella","label","roller"]
Output: ["e","l","l"]

Example 2:

Input: words = ["cool","lock","cook"]
Output: ["c","o"]
 
Constraints:

- 1 <= words.length <= 100
- 1 <= words[i].length <= 100
- words[i] consists of lowercase English letters.

*/

class Solution {
public:
    vector<string> commonChars(vector<string>& words) {
        std::unordered_map<char, int> min_freq;
        
        for (char c : words[0]) {
            min_freq[c]++;
        }
        

        for (int i = 1; i < words.size(); i++) {
            std::unordered_map<char, int> freq;

            for (char c : words[i]) {
                freq[c]++;
            }

            for (auto& [c, count] : min_freq) {
                count = min(count, freq[c]);
            }
        }
        
        std::vector<string> result;

        for (auto& [c, count] : min_freq) {
            while (count > 0) {
                result.push_back(string(1, c));
                count--;
            }
        }

        return result;
    }
};