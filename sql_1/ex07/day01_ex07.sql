SELECT order_date, name || ' (age:' || age || ')' AS person_information
FROM person_order AS po JOIN person AS p ON po.person_id = p.id
ORDER BY order_date, person_information;