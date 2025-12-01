set enable_seqscan = OFF;

EXPLAIN ANALYZE
SELECT pizza_name, name AS "pizzeria_name"
FROM menu AS m JOIN pizzeria AS p ON m.pizzeria_id = p.id;

/*
Nested Loop  (cost=0.29..63.61 rows=19 width=64) (actual time=0.042..0.066 rows=19 loops=1)
  ->  Index Scan using idx_menu_pizzeria_id on menu m  (cost=0.14..12.42 rows=19 width=40) (actual time=0.028..0.033 rows=19 loops=1)
  ->  Index Scan using pizzeria_pkey on pizzeria p  (cost=0.15..2.69 rows=1 width=40) (actual time=0.001..0.001 rows=1 loops=19)
        Index Cond: (id = m.pizzeria_id)
Planning Time: 0.153 ms
Execution Time: 0.092 ms
*/