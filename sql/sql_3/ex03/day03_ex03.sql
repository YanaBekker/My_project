WITH person_pizzeria AS (
	SELECT p.gender, pz.name AS pizzeria_name
	FROM person AS p JOIN person_visits AS pv ON p.id = pv.person_id 
					 JOIN pizzeria AS pz ON pz.id = pv.pizzeria_id 
)
(SELECT pizzeria_name FROM person_pizzeria WHERE gender = 'female'
EXCEPT ALL
SELECT pizzeria_name FROM person_pizzeria WHERE gender = 'male')
UNION ALL
(SELECT pizzeria_name FROM person_pizzeria WHERE gender = 'male'
EXCEPT ALL
SELECT pizzeria_name FROM person_pizzeria WHERE gender = 'female')
ORDER BY pizzeria_name;
