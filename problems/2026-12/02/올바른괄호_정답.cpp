// 의도: '('는 push, ')'는 짝을 하나 pop.
// ')'인데 스택이 비었으면 실패, 다 돌고 나서 스택이 비어 있어야 성공.
// 내 풀이와 차이: 거의 같음. 마지막 판단을 st.empty() 한 줄로 반환.

#include <stack>
#include <string>

using namespace std;

bool solution(string s) {
    stack<char> st;
    for (char c : s) {
        if (c == '(') {
            st.push(c);
        } else {
            if (st.empty()) return false;
            st.pop();
        }
    }
    return st.empty();
}
