SELECT 
    COALESCE(p.name, '-') AS person_name,
    COALESCE(pv.visit_date::text, '0') AS visit_date,
    COALESCE(piz.name, '-') AS pizzeria_name
FROM (SELECT * FROM person_visits WHERE visit_date BETWEEN '2022-01-01' AND '2022-01-03') AS pv
FULL JOIN person AS p ON p.id = pv.person_id
FULL JOIN pizzeria AS piz ON piz.id = pv.pizzeria_id
ORDER BY person_name, visit_date, pizzeria_name;