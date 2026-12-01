# 스택 / 큐 / 덱

## 한 줄 요약

- **스택**: 나중에 넣은 게 먼저 나온다 (LIFO). "가장 최근 것"만 보면 될 때.
- **큐**: 먼저 넣은 게 먼저 나온다 (FIFO). "들어온 순서대로" 처리할 때.
- **덱**: 앞뒤 양쪽에서 넣고 뺄 수 있다. 스택과 큐를 동시에 써야 할 때.

## 언제 쓰나 — 문제에서 보이는 신호

| 신호 | 자료구조 |
|---|---|
| "직전 값과 비교", "연속된 것 제거", 괄호·태그 짝 맞추기 | 스택 |
| "각 원소에서 처음으로 더 큰/작은 값" | 스택 (단조 스택) |
| 되돌리기(undo), 중첩된 구조 풀기 | 스택 |
| "들어온 순서대로", 대기열, 순서대로 처리하는 시뮬레이션 | 큐 |
| 최단거리(가중치 없음) 탐색 | 큐 (BFS — 1월에 다시 나옴) |
| 앞뒤 양쪽 조작, 회전, 구간을 밀면서 최댓값 | 덱 |

## C++ 대표 코드

```cpp
#include <iostream>
#include <stack>
#include <queue>
#include <deque>
#include <vector>
using namespace std;

int main() {
    stack<int> st;
    st.push(1);              // 넣기
    int t = st.top();        // 맨 위 보기 (꺼내지 않음)
    st.pop();                // 맨 위 제거 (값 반환 X)

    queue<int> q;
    q.push(1);
    int f = q.front();       // 맨 앞 보기
    q.pop();                 // 맨 앞 제거

    deque<int> dq;
    dq.push_back(1); dq.push_front(0);
    dq.pop_back();   dq.pop_front();

    // 여러 정보를 함께 넣을 때
    queue<pair<int, int>> qp;          // (인덱스, 값) 등
    qp.push({0, 5});
    auto [idx, val] = qp.front();      // C++17 구조화 바인딩
}
```

### 패턴 1: 꺼내기 전에 항상 비었는지 확인
```cpp
while (!st.empty() && 조건(st.top())) {
    st.pop();
}
```

### 패턴 2: 단조 스택 — "오른쪽에서 처음으로 나보다 큰 값의 위치"
```cpp
vector<int> nextGreater(const vector<int>& a) {
    int n = a.size();
    vector<int> res(n, -1);
    stack<int> st;                       // 아직 답을 못 찾은 인덱스들
    for (int i = 0; i < n; i++) {
        while (!st.empty() && a[st.top()] < a[i]) {
            res[st.top()] = i;           // i가 st.top()의 답
            st.pop();
        }
        st.push(i);
    }
    return res;                          // 각 인덱스는 한 번씩만 push/pop → O(n)
}
```

## 시간복잡도

- push / pop / top / front: 모두 **O(1)**
- 단조 스택 전체: 원소마다 한 번씩만 넣고 빼므로 **O(n)** (이중 반복문처럼 보여도)

## 자주 하는 실수

- `pop()`은 값을 돌려주지 않는다 → `top()`/`front()`로 먼저 읽고 `pop()`.
- 빈 스택/큐에서 `top()`, `front()`, `pop()` → 런타임 에러. **항상 `empty()` 먼저.**
- `queue`와 `stack`은 반복자로 순회가 안 된다. 전체를 봐야 하면 `deque`나 `vector`.
- 스택에 **값**을 넣을지 **인덱스**를 넣을지 먼저 정하기. 기간·거리를 구하는 문제는 대부분 인덱스.

## 접근 팁

- 먼저 "처리 순서"를 본다: 가장 최근 것부터면 스택, 들어온 순서대로면 큐.
- 시뮬레이션 문제는 시간을 1초씩 흘릴지, 사건 단위로 건너뛸지 먼저 정한다.
- 예제 하나를 손으로 따라가며 매 단계 스택/큐 안에 뭐가 있는지 적어보면 구현이 쉬워진다.

## 문제에서 배운 것

### 직전 값과 비교 (연속 중복 제거)
- 연속으로 같은 값만 지우면 되니까, 마지막으로 남긴 값(변수 하나 또는 `answer.back()`)과만 비교하면 된다 — 스택의 `top()` 역할 (12/01 같은 숫자는 싫어)
- (다른 방법) `arr.erase(unique(arr.begin(), arr.end()), arr.end());` — `unique`는 연속된 중복만 뒤로 밀어내고 새 끝을 돌려준다. `#include <algorithm>` 필요 (12/01 같은 숫자는 싫어)

## 푼 문제

| 날짜 | 문제 | 구간 | 결과 |
|---|---|---|---|
| 12/01 | 같은 숫자는 싫어 | 📚 학습 | ✅ |
