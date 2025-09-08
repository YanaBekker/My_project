WITH person_pizzeria AS (
	SELECT pz.name AS pizzeria_name, p.gender
	FROM person_order AS po JOIN person AS p ON p.id = po.person_id 
					 JOIN menu AS m ON m.id = po.menu_id 
					 JOIN pizzeria AS pz ON pz.id = m.pizzeria_id  
)
(SELECT pizzeria_name FROM person_pizzeria
EXCEPT 
SELECT pizzeria_name FROM person_pizzeria WHERE gender = 'male')
UNION
(SELECT pizzeria_name FROM person_pizzeria
EXCEPT 
SELECT pizzeria_name FROM person_pizzeria WHERE gender = 'female')
ORDER BY pizzeria_name;