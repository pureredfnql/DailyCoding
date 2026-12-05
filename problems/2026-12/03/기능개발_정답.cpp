// 의도: 큐. 작업마다 "남은 일수"를 먼저 계산해 큐에 넣고,
// 맨 앞 작업의 일수보다 작거나 같은 뒤 작업들을 같이 빼서 한 번에 배포한다.
// 내 풀이와 차이: 하루씩 시뮬레이션하지 않고 일수를 미리 계산 → O(n).

#include <queue>
#include <vector>

using namespace std;

vector<int> solution(vector<int> progresses, vector<int> speeds) {
    queue<int> q;
    for (int i = 0; i < progresses.size(); i++) {
        int days = (100 - progresses[i] + speeds[i] - 1) / speeds[i];   // 올림 나눗셈
        q.push(days);
    }

    vector<int> answer;
    while (!q.empty()) {
        int day = q.front();
        int cnt = 0;
        while (!q.empty() && q.front() <= day) {
            q.pop();
            cnt++;
        }
        answer.push_back(cnt);
    }
    return answer;
}
