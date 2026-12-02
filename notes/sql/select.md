# SQL 기본 조회 (SELECT)

## 한 줄 요약

테이블에서 원하는 **행**(WHERE)과 **열**(SELECT)을 골라, **정렬**(ORDER BY)해서, 필요하면 **몇 개만**(LIMIT) 보여준다.

## 쿼리 실행 순서 — 이것부터 다시 기억하기

```
FROM → WHERE → GROUP BY → HAVING → SELECT → ORDER BY → LIMIT
```

- 그래서 `WHERE`에서는 `SELECT`에서 만든 별칭을 못 쓴다.
- `ORDER BY`는 `SELECT` 다음이라 별칭을 쓸 수 있다 (MySQL).

## 언제 쓰나 — 문제에서 보이는 신호

| 지문 표현 | 문법 |
|---|---|
| "~인 것만", "~이고", "~이거나" | `WHERE` + `AND` / `OR` |
| "~ 중 하나에 해당하는" | `IN (...)` |
| "~ 이상 ~ 이하" | `BETWEEN a AND b` (양 끝 포함) |
| "~가 들어간", "~로 시작하는" | `LIKE '%x%'`, `LIKE 'x%'` |
| "~순으로, 같다면 ~순으로" | `ORDER BY a, b DESC` |
| "상위 N개", "가장 ~한 하나" | `ORDER BY` + `LIMIT N` |
| "중복 없이" | `DISTINCT` |
| "날짜를 2022-01-01 형식으로" | `DATE_FORMAT(d, '%Y-%m-%d')` |
| "소수점 N째 자리에서 반올림" / "N째 자리까지 출력" | `ROUND(x, N-1)` / `ROUND(x, N)` |
| "평균", "합계", "몇 개" (결과가 한 줄) | `AVG` / `SUM` / `COUNT` |
| "컬럼명은 ~로 지정" | `AS 별칭` |

## 문법 정리 (MySQL)

```sql
SELECT 컬럼1, 컬럼2 AS 별칭
FROM 테이블
WHERE 조건1
  AND (조건2 OR 조건3)
ORDER BY 컬럼1 ASC, 컬럼2 DESC
LIMIT 3;
```

- 비교: `=`, `<>`(같지 않음), `<`, `>=`, `IN`, `BETWEEN`, `LIKE`, `IS NULL`
- 날짜 일부 꺼내기: `YEAR(d)`, `MONTH(d)`, `DAY(d)`
- 날짜 형식 바꾸기: `DATE_FORMAT(d, '%Y-%m-%d')` (`%Y` 4자리 연도, `%m` 월, `%d` 일)
- 문자열은 작은따옴표 `'...'`

### 소수점 반올림 · 올림 · 버림

| 함수 | 하는 일 | 예시 → 결과 |
|---|---|---|
| `ROUND(x, n)` | 소수점 **n자리까지** 남기고 반올림 | `ROUND(3.14159, 2)` → `3.14` |
| `ROUND(x)` | 정수로 반올림 (`n = 0`과 같음) | `ROUND(2.5)` → `3` |
| `ROUND(x, -n)` | 정수 부분 n자리에서 반올림 | `ROUND(1234, -2)` → `1200` |
| `CEIL(x)` / `CEILING(x)` | 올림 (정수) | `CEIL(2.1)` → `3` |
| `FLOOR(x)` | 내림 (정수) | `FLOOR(2.9)` → `2` |
| `TRUNCATE(x, n)` | 소수점 n자리까지 **버림** (n 필수) | `TRUNCATE(3.789, 1)` → `3.7` |

- 지문 해석: "소수점 **셋째 자리에서** 반올림" = 둘째 자리까지 남김 → `ROUND(x, 2)`. "첫째 자리에서 반올림" → `ROUND(x, 0)` 또는 `ROUND(x)`.
- `TRUNCATE`는 `n`을 빼먹으면 에러. 버림을 정수로 하려면 `TRUNCATE(x, 0)` 또는 `FLOOR(x)` (음수에서는 둘이 다름: `FLOOR(-2.5)` = `-3`, `TRUNCATE(-2.5, 0)` = `-2`).
- 평균처럼 계산 결과를 반올림할 때는 함수로 감싼다: `ROUND(AVG(SCORE), 1) AS AVG_SCORE` — 별칭을 지문대로 붙이는 것 잊지 말기.

### 집계 함수 맛보기 — 결과를 한 줄로 (자세한 건 12/7 집계 함수 주제)

| 함수 | 하는 일 |
|---|---|
| `AVG(col)` | 평균 |
| `SUM(col)` | 합계 |
| `COUNT(*)` / `COUNT(col)` | 행 개수 / `col`이 NULL 아닌 행 개수 |
| `MAX(col)` / `MIN(col)` | 최댓값 / 최솟값 |

- 실행 순서대로: `WHERE`로 행을 먼저 거른 **뒤** 남은 행들로 계산한다. → "~인 것들의 평균"은 조건을 `WHERE`에.
- `GROUP BY` 없이 집계 함수를 쓰면 결과는 **딱 한 줄**.
- `AVG`, `SUM`은 NULL인 행을 빼고 계산한다.
- 함수는 겹쳐 쓸 수 있다: 안쪽부터 계산 → `ROUND(AVG(col), 1)`.
- 계산 결과 컬럼은 이름이 `ROUND(AVG(col), 1)`처럼 지저분하게 나온다 → 지문이 정한 이름으로 `AS 별칭`.
- 키워드·함수는 대소문자 상관없이 동작하지만(`avg` = `AVG`), 읽기 쉽게 **대문자**로 통일하자.

```sql
-- 3학년 학생의 평균 점수를 소수점 첫째 자리까지 (가상의 STUDENT 테이블)
SELECT ROUND(AVG(SCORE), 1) AS AVG_SCORE
FROM STUDENT
WHERE GRADE = 3;
```

예시 (가상의 테이블 `STUDENT(ID, NAME, GRADE, SCORE, JOIN_DATE)`):

```sql
-- 3학년 중 80점 이상인 학생을 점수 높은 순, 같으면 이름순으로 5명
SELECT ID, NAME, SCORE
FROM STUDENT
WHERE GRADE = 3
  AND SCORE >= 80
ORDER BY SCORE DESC, NAME ASC
LIMIT 5;

-- 2024년 3월에 가입한 학생의 이름과 가입일(YYYY-MM-DD)
SELECT NAME, DATE_FORMAT(JOIN_DATE, '%Y-%m-%d') AS JOIN_DATE
FROM STUDENT
WHERE YEAR(JOIN_DATE) = 2024
  AND MONTH(JOIN_DATE) = 3
ORDER BY ID;
```

## 대표 쿼리 틀

```sql
SELECT [출력 컬럼 — 지문에 나온 순서·이름 그대로]
FROM [테이블]
WHERE [조건]
ORDER BY [1차 기준] [ASC|DESC], [2차 기준] [ASC|DESC];
```

지문을 읽으면서 **① 출력 컬럼 ② 조건 ③ 정렬**을 따로 표시해두고 틀에 채운다.

## 자주 하는 실수

- 출력 컬럼의 **순서·이름(별칭)** 이 지문과 다르면 오답이다.
- **2차 정렬 누락**: "같다면 ~순으로"를 놓치기 쉽다.
- `AND`와 `OR`를 섞을 때 괄호를 빼먹음: `A AND B OR C`는 `(A AND B) OR C`로 해석된다.
- 날짜 출력 형식: 예시 출력이 `2022-05-01`인데 그냥 출력하면 시간까지 붙는다 → `DATE_FORMAT`.
- `= NULL`은 항상 거짓이다 → `IS NULL` (NULL 처리 주제에서 자세히).

## 접근 팁

- 먼저 **테이블 구조(컬럼명·자료형)** 와 **예시 출력**을 본다.
- 실행한 뒤 예시 출력과 컬럼 순서·형식을 한 줄씩 비교한다.
- 막히면 조건을 하나씩 빼고 실행해보면서 어디서 결과가 달라지는지 찾는다.

## 문제에서 배운 것

### AVG · ROUND
- `AVG(컬럼)`으로 평균. `ROUND(값)`은 소수 첫째 자리에서 반올림해 정수로, 소수 첫째 자리까지 남기려면 `ROUND(값, 1)` (12/01 평균 일일 대여 요금 구하기)

### AS (별칭)
- 결과 컬럼 이름은 `AS 별칭`으로 지문에 나온 이름 그대로 맞춰야 정답 처리된다 (12/01 평균 일일 대여 요금 구하기)

### MONTH() · 여러 조건 AND
- 날짜에서 월만 비교할 땐 `MONTH(d) = 3`. 반환값이 숫자라 `03`이라고 써도 같다. 조건이 여러 개면 `AND`로 이어 붙이기 (12/02 3월에 태어난 여성 회원 목록 출력하기)

### IS NOT NULL
- NULL 제외는 `컬럼 IS NOT NULL`. `<> NULL`이나 `!= NULL`은 항상 거짓이라 결과가 0줄이 된다 (12/02 3월에 태어난 여성 회원 목록 출력하기)

## 푼 문제

| 날짜 | 문제 | 구간 | 결과 |
|---|---|---|---|
| 12/01 | 평균 일일 대여 요금 구하기 | 📚 학습 | ✅ |
| 12/02 | 3월에 태어난 여성 회원 목록 출력하기 | 📚 학습 | ✅ |
