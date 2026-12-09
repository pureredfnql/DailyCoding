// 의도: 최대 힙. 가장 무거운 두 돌을 꺼내 부딪히고, 남은 무게(차이)가 있으면 다시 넣는다.
// 돌이 하나 이하가 되면 끝. 비었으면 0, 남았으면 그 무게.
// 내 풀이와 차이: while(true) 안에서 size를 확인하는 대신 반복 조건을 size() > 1로 두고 끝난 뒤 한 번에 반환.

#include <queue>
#include <vector>

using namespace std;

class Solution {
public:
    int lastStoneWeight(vector<int>& stones) {
        priority_queue<int> pq(stones.begin(), stones.end());   // 최대 힙

        while (pq.size() > 1) {
            int y = pq.top(); pq.pop();   // 가장 무거운 돌
            int x = pq.top(); pq.pop();   // 두 번째로 무거운 돌
            if (y != x) pq.push(y - x);
        }
        return pq.empty() ? 0 : pq.top();
    }
};
