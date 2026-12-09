class Solution {
public:
    int lastStoneWeight(vector<int>& stones) {
        priority_queue<int> pq(stones.begin(), stones.end());
        while(true){
            if(pq.size() == 1) return pq.top();
            else if (pq.size() == 0) return 0;
            else{
                int num_1 = pq.top();
                pq.pop();
                int num_2 = pq.top();
                pq.pop();
                if(num_1- num_2 > 0) pq.push(num_1-num_2);
            }
        }
    }
};