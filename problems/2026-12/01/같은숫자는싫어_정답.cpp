// 의도: 스택처럼 "마지막으로 남긴 값"만 보면 된다.
// 결과 벡터의 back()과 다를 때만 넣는다. 비어 있으면 무조건 넣기.
// 내 풀이와 차이: current 변수 대신 answer.back()을 써서 arr가 비었을 때 arr[0] 접근을 피함.

#include <vector>

using namespace std;

vector<int> solution(vector<int> arr) {
    vector<int> answer;
    for (int x : arr) {
        if (answer.empty() || answer.back() != x) {
            answer.push_back(x);
        }
    }
    return answer;
}
