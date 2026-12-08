#include <bits/stdc++.h>
using namespace std;

int solution(vector<int> scoville, int K) {
    int answer = 0;
    priority_queue<int,vector<int>, greater<int>> pq(scoville.begin(), scoville.end());
    while(true){
        if(pq.top() >= K) break;
        if(pq.size() <= 1){
            return -1;
        }
        if(pq.size()>=2){
            int num_1 = pq.top();
            pq.pop();
            int num_2 = pq.top();
            pq.pop();
            pq.push(num_1 + num_2 * 2);
            answer+=1;
        }
    }
    return answer;
}