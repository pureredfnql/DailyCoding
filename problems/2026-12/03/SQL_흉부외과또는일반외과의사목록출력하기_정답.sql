-- 의도: IN으로 진료과 두 개 고르기 + DATE_FORMAT + 2단 정렬(고용일 DESC, 이름 ASC)
-- 내 풀이와 차이: OR 대신 IN, 문자열은 작은따옴표, HIRE_YMD를 DATE_FORMAT으로 출력 형식 맞춤.

SELECT DR_NAME,
       DR_ID,
       MCDP_CD,
       DATE_FORMAT(HIRE_YMD, '%Y-%m-%d') AS HIRE_YMD
FROM DOCTOR
WHERE MCDP_CD IN ('CS', 'GS')
ORDER BY HIRE_YMD DESC, DR_NAME ASC;
