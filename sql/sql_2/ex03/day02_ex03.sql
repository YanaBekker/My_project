WITH all_date AS (SELECT generate_series('2022-01-01'::date, '2022-01-10'::date, '1 day') AS date)
SELECT all_date.date::date AS missing_date
FROM all_date LEFT JOIN person_visits pv ON all_date.date = pv.visit_date 
    										AND (pv.person_id = 1 OR pv.person_id = 2)
WHERE pv.visit_date IS NULL
ORDER BY missing_date;