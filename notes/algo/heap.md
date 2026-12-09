# 힙 (우선순위 큐)

## 한 줄 요약

넣고 빼는 동안 **항상 가장 큰(또는 가장 작은) 값**을 바로 꺼낼 수 있는 자료구조. C++에선 `priority_queue`.
넣기·빼기 O(log n), 맨 위 보기 O(1).

## 언제 쓰나 — 문제에서 보이는 신호

| 신호 | 쓰는 것 |
|---|---|
| "매번 가장 작은/큰 것을 꺼내서 처리하고, 결과를 다시 넣는다" | 힙 (값이 계속 바뀌니 정렬 한 번으론 안 됨) |
| "K번째로 큰/작은 값", "상위 K개를 유지" | 크기 K짜리 힙 |
| 작업 스케줄링: "지금 처리할 수 있는 것 중 가장 짧은/급한 것 먼저" | 최소 힙 + 시간 순 정렬 |
| 최댓값과 최솟값을 둘 다 꺼내야 함 | 힙 두 개 또는 `multiset` |
| 가중치 있는 최단거리 | 최소 힙 (다익스트라 — 2월에 다시 나옴) |

> 핵심: 정렬은 "한 번 줄 세우고 끝"일 때, 힙은 "넣고 빼면서 계속 최솟값/최댓값이 필요"할 때.

## C++ 대표 코드

```cpp
#include <iostream>
#include <queue>
#include <vector>
#include <functional>   // greater<>
using namespace std;

int main() {
    // 1) 최대 힙 (기본) — top()이 가장 큰 값
    priority_queue<int> maxHeap;
    maxHeap.push(3);
    maxHeap.push(7);
    int big = maxHeap.top();      // 7
    maxHeap.pop();                // 값 반환 X → top()으로 먼저 읽기

    // 2) 최소 힙 — top()이 가장 작은 값
    priority_queue<int, vector<int>, greater<int>> minHeap;

    // 3) vector로 한 번에 만들기 (O(n))
    vector<int> v = {5, 1, 4};
    priority_queue<int, vector<int>, greater<int>> pq(v.begin(), v.end());

    // 4) pair — first 기준, 같으면 second 기준으로 비교
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pqp;
    pqp.push({2, 0});             // {우선순위, 인덱스} 등
    auto [p, idx] = pqp.top();
}
```

### 패턴 1: 두 개 꺼내서 합쳐 다시 넣기
```cpp
while (pq.size() >= 2 && 조건(pq.top())) {   // 두 개 꺼낼 수 있는지 먼저
    int a = pq.top(); pq.pop();
    int b = pq.top(); pq.pop();
    pq.push(합친 값(a, b));
}
// 반복이 끝났는데도 조건을 못 맞췄으면 실패 처리
```

### 패턴 2: 크기 K 유지 → top()이 K번째로 큰 값
```cpp
priority_queue<int, vector<int>, greater<int>> pq;   // 최소 힙
for (int x : nums) {
    pq.push(x);
    if (pq.size() > k) pq.pop();    // 가장 작은 걸 버림
}
// pq.top() == K번째로 큰 값
```

### 커스텀 비교 (필요할 때만)
```cpp
struct Cmp {
    bool operator()(const pair<int, int>& a, const pair<int, int>& b) const {
        return a.second > b.second;   // second가 작은 게 top → "반대로" 쓴다
    }
};
priority_queue<pair<int, int>, vector<pair<int, int>>, Cmp> pq;
```

## 시간복잡도

- `push` / `pop`: **O(log n)**, `top` / `size` / `empty`: **O(1)**
- n개를 하나씩 push: O(n log n), 생성자에 범위로 넣기: O(n)
- 매번 `sort`를 다시 하면 O(n² log n) → 힙으로 바꾸면 O(n log n)

## 자주 하는 실수

- `priority_queue<int>`는 **최대 힙**이다. 최소 힙은 `greater<int>`.
- 비교자 방향이 `sort`와 **반대**: `greater`를 넣으면 작은 값이 top. 커스텀 비교도 "top에 오고 싶은 쪽이 `false`".
- 빈 힙에서 `top()`/`pop()` → 런타임 에러. 두 개를 꺼낼 땐 `size() >= 2`부터 확인.
- 중간 원소를 지우거나 순회할 수 없다. 필요하면 `multiset`.
- 합·곱이 커질 수 있으면 `long long`.

## 접근 팁

- "가장 작은 것부터 계속 처리"가 보이면 먼저 힙을 떠올린다.
- 꺼내고 → 처리하고 → 다시 넣는 흐름을 손으로 예제 하나 따라가 본다.
- 실패 조건(원소가 모자라서 더 못 꺼냄)을 반복문 조건에 같이 넣는다.

## 문제에서 배운 것

### priority_queue로 최댓값 추적
- 큐로 순서를 돌리면서 "남은 것 중 최댓값"이 필요하면 `priority_queue<int>`에 값을 다 넣고 `top()`과 비교, 처리할 때 `pop()` (12/05 프로세스 — 정답 파일 참고)

### 최소 힙으로 "가장 작은 두 개 꺼내 섞기" 반복
- `priority_queue<int, vector<int>, greater<int>> pq(v.begin(), v.end());`로 벡터를 한 번에 최소 힙으로 (12/08 더 맵게)
- 반복문 안 조건 순서가 중요: ① 성공 조건(`top() >= K`)이면 끝 → ② 아니면 실패 조건(`size() < 2`)이면 `-1` → ③ 그다음 두 개 꺼내 섞기. 순서가 꼬이면 예외 케이스에서 틀린다 (12/08 더 맵게)
- (다른 방법) `while (pq.top() < K)`로 성공 조건을 반복문 조건에 올리면 `while(true)` + `break`보다 짧다. 섞은 값이 커질 수 있으니 `long long` 힙이 안전 (12/08 더 맵게)

### 최대 힙으로 "가장 큰 두 개 꺼내기" 반복
- 기본 `priority_queue<int>`가 최대 힙. 반복문 맨 위에서 종료 조건부터: `size() == 1`이면 `top()`, `size() == 0`이면 `0` → 아니면 두 개 꺼내 차이가 0보다 클 때만 다시 넣기 (12/09 Last Stone Weight)
- (다른 방법) `while (pq.size() > 1)`로 돌리고 끝난 뒤 `pq.empty() ? 0 : pq.top()` 한 줄로 반환 (12/09 Last Stone Weight)

## 푼 문제

| 날짜 | 문제 | 구간 | 결과 |
|---|---|---|---|
| 12/08 | 더 맵게 | 📚 학습 | ✅ |
| 12/09 | 1046. Last Stone Weight | 📚 학습 | ✅ |
