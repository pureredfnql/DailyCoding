#include <bits/stdc++.h>

using namespace std;

bool solution(string s)
{
    stack<char> st;
    for(auto&k : s){
        if(k == '('){
            st.push(k);
        }
        else{
            if(!st.empty()) st.pop();
            else return false;
        }
    }
    if(st.size() == 0){
        return true;
    }
    return false;
}