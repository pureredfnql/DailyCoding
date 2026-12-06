// 의도: 큐로 "다리 칸"을 표현. 다리 길이만큼 0을 채워 두고 매초 한 칸씩 밀어낸다.
// 맨 앞 칸이 빠지면 그 무게를 빼고, 다음 트럭을 올릴 수 있으면 트럭을, 아니면 0(빈 칸)을 넣는다.
// 내 풀이와 차이: 나가는 시각을 저장하는 대신 칸 자체를 큐로 둠. Q를 전역이 아니라 함수 안에 선언.

#include <queue>
#include <vector>

using namespace std;

int solution(int bridge_length, int weight, vector<int> truck_weights) {
    queue<int> bridge;                     // 다리 위 각 칸의 무게 (0 = 빈 칸)
    for (int i = 0; i < bridge_length; i++) bridge.push(0);

    int time = 0;
    int onBridge = 0;                      // 다리 위 무게 합
    int idx = 0;

    while (idx < truck_weights.size()) {
        time++;
        onBridge -= bridge.front();        // 맨 앞 칸이 다리를 빠져나감
        bridge.pop();

        if (onBridge + truck_weights[idx] <= weight) {
            bridge.push(truck_weights[idx]);
            onBridge += truck_weights[idx];
            idx++;
        } else {
            bridge.push(0);
        }
    }
    return time + bridge_length;           // 마지막 트럭이 다 건너는 시간까지
}
