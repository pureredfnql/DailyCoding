#include <bits/stdc++.h>

using namespace std;

vector<int> solution(vector<int> arr) 
{
    vector<int> answer;
    int current = arr[0];
    answer.push_back(current);
    for(int i = 1; i< arr.size(); i++){
        if(arr[i] == current) continue;
        current = arr[i];
        answer.push_back(current);
    }

    return answer;
}