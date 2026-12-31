class Solution {
public:
    vector<int> twoSum(vector<int>& nums, int target) {
        std::unordered_map<int, int> hashmap;

        //loop through the vector
        for(int i = 0; i < nums.size(); i++){
            int compliment = target - nums[i];

            //check if the compliment is in the hashmap
            if(hashmap.count(compliment)){
                return {i, hashmap[compliment]};
            }

            //push the current value into the hashmap
            hashmap.insert({nums[i], i});
        }
        return {};
    }
};