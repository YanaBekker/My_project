WITH all_menu AS (
	SELECT pizza_name, pz.name AS pizzeria_name, price, m.id
	FROM menu AS m JOIN pizzeria AS pz ON m.pizzeria_id = pz.id
)
SELECT m1.pizza_name, m1.pizzeria_name AS pizzeria_name_1, m2.pizzeria_name AS pizzeria_name_2, m1.price 
FROM all_menu AS m1 
JOIN all_menu AS m2 
ON m1.pizza_name = m2.pizza_name AND m1.price = m2.price AND m1.id > m2.id 
ORDER BY m1.pizza_name;