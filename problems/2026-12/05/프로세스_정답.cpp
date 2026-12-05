// 의도: 큐(대기열 순서) + 우선순위 큐(남은 것 중 최댓값)
// 맨 앞 프로세스보다 높은 우선순위가 남아 있으면 뒤로 보내고, 아니면 실행한다.
// 내 풀이와 차이: map으로 우선순위별 개수를 세는 대신 priority_queue의 top()으로 최댓값을 바로 확인.

#include <queue>
#include <utility>
#include <vector>

using namespace std;

int solution(vector<int> priorities, int location) {
    queue<pair<int, int>> q;   // {우선순위, 원래 위치}
    priority_queue<int> pq;    // 남은 우선순위 중 최댓값

    for (int i = 0; i < priorities.size(); i++) {
        q.push({priorities[i], i});
        pq.push(priorities[i]);
    }

    int order = 0;
    while (!q.empty()) {
        auto [p, idx] = q.front();
        q.pop();

        if (p < pq.top()) {     // 더 높은 게 남아 있음 → 맨 뒤로
            q.push({p, idx});
            continue;
        }

        pq.pop();               // 실행
        order++;
        if (idx == location) return order;
    }
    return order;
}
