# SQL 집계 함수 (SUM, MAX, MIN)

## 한 줄 요약

여러 행을 **하나의 값**으로 줄인다: 개수(`COUNT`), 합(`SUM`), 평균(`AVG`), 최댓값(`MAX`), 최솟값(`MIN`).
`GROUP BY`가 없으면 테이블 전체(또는 `WHERE`로 거른 행들)가 한 줄이 된다.

## 언제 쓰나 — 문제에서 보이는 신호

| 지문 표현 | 문법 |
|---|---|
| "몇 개", "몇 마리", "몇 명" | `COUNT(*)` |
| "중복을 제외한 개수", "몇 종류" | `COUNT(DISTINCT col)` |
| "합계", "총 ~" | `SUM(col)` |
| "평균" | `AVG(col)` (+ `ROUND`) |
| "가장 ~한 값", "가장 최근/오래된 날짜" | `MAX(col)` / `MIN(col)` |
| "가장 ~한 **행의 정보**를 출력" | 서브쿼리 `WHERE col = (SELECT MAX(col) …)` 또는 `ORDER BY` + `LIMIT 1` |

## 문법 정리 (MySQL)

가상의 테이블 `ORDERS(ORDER_ID, CUSTOMER, AMOUNT, COUPON, ORDER_DATE)`

| 함수 | 하는 일 | NULL |
|---|---|---|
| `COUNT(*)` | 행 개수 | NULL 행도 센다 |
| `COUNT(col)` | `col`이 NULL이 아닌 행 개수 | 뺀다 |
| `COUNT(DISTINCT col)` | 서로 다른 값 개수 | 뺀다 |
| `SUM(col)` / `AVG(col)` | 합 / 평균 | 뺀다 (AVG 분모에서도 빠짐) |
| `MAX(col)` / `MIN(col)` | 최댓값 / 최솟값 (숫자·날짜·문자열 다 됨) | 뺀다 |

```sql
-- 전체 주문 수와 쿠폰을 쓴 주문 수
SELECT COUNT(*) AS TOTAL,
       COUNT(COUPON) AS USED_COUPON
FROM ORDERS;

-- 가장 최근 주문일 (값 하나만)
SELECT MAX(ORDER_DATE) AS LAST_ORDER
FROM ORDERS;

-- 주문한 고객이 몇 명인지 (중복 제거)
SELECT COUNT(DISTINCT CUSTOMER) AS CUSTOMERS
FROM ORDERS;
```

### 최댓값 "행" 찾기 — 값이 아니라 그 행의 다른 컬럼까지

```sql
-- 방법 1: 서브쿼리 (동점이면 모두 나옴)
SELECT ORDER_ID, CUSTOMER, AMOUNT
FROM ORDERS
WHERE AMOUNT = (SELECT MAX(AMOUNT) FROM ORDERS);

-- 방법 2: 정렬 후 하나 (동점이어도 하나만)
SELECT ORDER_ID, CUSTOMER, AMOUNT
FROM ORDERS
ORDER BY AMOUNT DESC
LIMIT 1;
```

## 대표 쿼리 틀

```sql
SELECT 집계함수(컬럼) AS 지문의_별칭
FROM [테이블]
WHERE [집계 전에 거를 조건];
```

```sql
SELECT [출력 컬럼들]
FROM [테이블]
WHERE [컬럼] = (SELECT MAX([컬럼]) FROM [테이블]);
```

## 자주 하는 실수

- `SELECT CUSTOMER, MAX(AMOUNT) FROM ORDERS` → `CUSTOMER`는 최댓값 행의 고객이 **아니다** (에러 또는 아무 행 값). 행 정보가 필요하면 서브쿼리.
- `COUNT(col)`은 NULL을 안 센다. "전체 개수"는 `COUNT(*)`.
- `WHERE`에는 집계 함수를 못 쓴다 (`WHERE MAX(x) > 3` ✗) → 서브쿼리나 `HAVING`(GROUP BY 주제).
- 결과 컬럼 이름: 지문이 정한 별칭을 `AS`로 붙이기. 한글 별칭도 그대로.

## 접근 팁

- 출력이 **한 줄(값 하나)** 인지, **행 정보**인지 먼저 구분한다.
- 행 정보면 "동점일 때 다 출력?"을 확인 → 다 출력이면 서브쿼리, 하나면 `LIMIT 1`.

## 문제에서 배운 것

### AVG · ROUND
- `AVG(컬럼)`으로 평균. `ROUND(값)`은 소수 첫째 자리에서 반올림해 정수로, 소수 첫째 자리까지 남기려면 `ROUND(값, 1)` (12/01 평균 일일 대여 요금 구하기)

### MAX · 한글 별칭
- `MAX(날짜컬럼)` = 가장 최근 날짜. 숫자뿐 아니라 날짜·문자열에도 된다. 별칭이 한글이면 `AS 시간`처럼 그대로 (12/08 최댓값 구하기)

### 서브쿼리로 최댓값 행 찾기
- `WHERE PRICE = (SELECT MAX(PRICE) FROM 테이블)` — 괄호 안 서브쿼리가 먼저 값 하나를 만들고, 바깥 쿼리가 그 값과 같은 행을 고른다. 동점이면 다 나온다 (12/09 가격이 제일 비싼 식품의 정보 출력하기)
- (다른 방법) `ORDER BY PRICE DESC LIMIT 1` — 동점이어도 한 행만 (12/09 가격이 제일 비싼 식품의 정보 출력하기)

## 푼 문제

| 날짜 | 문제 | 구간 | 결과 |
|---|---|---|---|
| 12/01 | 평균 일일 대여 요금 구하기 | 📚 학습 (SELECT 주에 풂) | ✅ |
| 12/08 | 최댓값 구하기 | 📚 학습 | ✅ |
| 12/09 | 가격이 제일 비싼 식품의 정보 출력하기 | 📚 학습 | ✅ |
