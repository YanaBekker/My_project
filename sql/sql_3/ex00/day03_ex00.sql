SELECT m.pizza_name, price, piz.name AS pizzeria_name, visit_date
FROM person AS p JOIN person_visits AS pv ON p.id = pv.person_id AND p.name = 'Kate'
				 JOIN pizzeria AS piz ON piz.id = pv.pizzeria_id 
				 JOIN menu AS m ON m.pizzeria_id  = piz.id AND m.price BETWEEN 800 AND 1000
ORDER BY  m.pizza_name, price, pizzeria_name;