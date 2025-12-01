set enable_seqscan = OFF;

CREATE UNIQUE INDEX idx_menu_unique ON menu (pizzeria_id, pizza_name);

EXPLAIN ANALYZE
SELECT 
FROM menu 
WHERE pizzeria_id > 2 AND pizza_name = 'sausage pizza';

/*
Index Only Scan using idx_menu_unique on menu  (cost=0.14..8.21 rows=1 width=0) (actual time=0.157..0.159 rows=2 loops=1)
Index Cond: ((pizzeria_id > 2) AND (pizza_name = 'sausage pizza'::text))
Heap Fetches: 2
Planning Time: 0.368 ms
Execution Time: 0.180 ms
*/