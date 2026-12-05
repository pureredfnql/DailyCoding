#include <bits/stdc++.h>

using namespace std;

map<int , int, greater<int>> m;

int solution(vector<int> priorities, int location) {
    queue<pair<int,int>>Q;
    queue<pair<int,int>>tmp;
    vector<pair<int,int>> result;
    for(auto&k : priorities){
        m[k]++;
    }
    for(int i = 0; i<priorities.size(); i++){
        Q.push({priorities[i], i});
    }
    for(auto [key, value] : m){
        while(value > 0){
            while(Q.front().first!=key){
                tmp.push(Q.front());
                Q.pop();
            }
            while(!tmp.empty()){
                Q.push(tmp.front());
                tmp.pop();
            }
            if(!Q.empty()){
                if(Q.front().second == location){
                    return result.size()+1;
                }
                else{
                    result.push_back(Q.front());
                    Q.pop();
                    value--;
                }
            }
        }
    }
    return 0;
}