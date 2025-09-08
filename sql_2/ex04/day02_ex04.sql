SELECT pizza_name, name AS pizzeria_name, price
FROM menu AS m JOIN pizzeria AS p ON m.pizzeria_id = p.id
WHERE pizza_name IN ('mushroom pizza', 'pepperoni pizza')
ORDER BY pizza_name, name;