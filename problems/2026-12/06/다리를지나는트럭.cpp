#include <bits/stdc++.h>

using namespace std;

queue<pair<int, int>> Q;


int solution(int bridge_length, int weight, vector<int> truck_weights) {
    int answer = 0;
    int current_weight = 0;
    int index = 0;
    while(true){
        if(index >= truck_weights.size() && Q.empty()) break;
        if(!Q.empty()){
            if(Q.front().second == answer){
                current_weight-=Q.front().first;
                Q.pop();
            }
        }
        if(index < truck_weights.size() && current_weight + truck_weights[index] <= weight){
            Q.push({truck_weights[index], answer+bridge_length});
            current_weight += truck_weights[index];
            index++;
        }
        answer++;
    }
    
    return answer;
}