// 의도: 최소 힙. 가장 작은 값이 K 이상이 될 때까지 가장 작은 두 개를 꺼내 섞어 다시 넣는다.
// 원소가 하나뿐인데 아직 K 미만이면 -1.
// 내 풀이와 차이: 성공 조건을 while 조건으로 올려 break를 없앰. 섞은 값이 int를 넘을 수 있어 long long.

#include <functional>
#include <queue>
#include <vector>

using namespace std;

int solution(vector<int> scoville, int K) {
    priority_queue<long long, vector<long long>, greater<long long>> pq(scoville.begin(), scoville.end());

    int answer = 0;
    while (pq.top() < K) {
        if (pq.size() < 2) return -1;   // 더 섞을 수 없음

        long long a = pq.top(); pq.pop();
        long long b = pq.top(); pq.pop();
        pq.push(a + b * 2);
        answer++;
    }
    return answer;
}
