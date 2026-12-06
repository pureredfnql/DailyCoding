> 코딩: 📚 학습 · 힙 · SQL: 📚 학습 · 집계 함수(SUM, MAX, MIN)
> 분량: 코딩 1 + SQL 1 (30~40분)
> 개념 노트: [힙](notes/algo/heap.md) · [SQL 집계 함수](notes/sql/aggregate.md) — 풀기 전에 5분만 읽기

| 구분 | 문제 | 링크 |
|---|---|---|
| 코딩 | [프로그래머스] 더 맵게 | https://school.programmers.co.kr/learn/courses/30/lessons/42626 |
| SQL | [프로그래머스] 최댓값 구하기 | https://school.programmers.co.kr/learn/courses/30/lessons/59415 |

**더 맵게 (코딩)**
- 쓰는 것: 최소 힙 (`priority_queue<int, vector<int>, greater<int>>`)
- 접근: 매번 가장 작은 두 개가 필요하고, 섞은 결과를 다시 넣어야 하니 정렬 한 번으론 안 된다 → 최소 힙. 노트의 "패턴 1: 두 개 꺼내서 합쳐 다시 넣기" 참고.
- 팁: 아무리 섞어도 안 되는 경우(원소가 1개 남았는데 아직 기준 미만)는 `-1`. 꺼내기 전에 `size()`부터 확인.

**최댓값 구하기 (SQL)**
- 쓰는 것: `MAX()` · `AS 별칭`
- 접근: 출력이 "값 하나"인지 "행 정보"인지 먼저 구분 → 이번엔 값 하나. 노트의 "문법 정리" 표 참고.
- 팁: 날짜 컬럼에도 `MAX`가 된다 (가장 최근 = 가장 큰 날짜). 별칭은 지문대로.
