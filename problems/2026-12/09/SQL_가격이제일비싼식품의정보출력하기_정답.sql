-- 의도: 서브쿼리로 최댓값을 구한 뒤, 그 값과 같은 행의 모든 정보를 출력
-- 내 풀이와 차이: 없음.

SELECT *
FROM FOOD_PRODUCT
WHERE PRICE = (
    SELECT MAX(PRICE)
    FROM FOOD_PRODUCT
);
