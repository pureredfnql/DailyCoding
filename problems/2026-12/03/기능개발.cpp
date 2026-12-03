#include <bits/stdc++.h>

using namespace std;


vector<int> solution(vector<int> progresses, vector<int> speeds) {
    vector<int> answer;
    int index = 0;
    while(index < progresses.size()){
        int cnt = 0;
        for(int i = 0; i<speeds.size(); i++){
            progresses[i] += speeds[i];
        }
        while(index < progresses.size() && progresses[index]>=100){
            index++;
            cnt += 1;
        }
        if(cnt != 0) answer.push_back(cnt);
    }
    return answer;
}