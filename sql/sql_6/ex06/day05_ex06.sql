set enable_seqscan = OFF;

EXPLAIN ANALYZE 
SELECT
    m.pizza_name AS pizza_name,
    max(rating) OVER (PARTITION BY rating ORDER BY rating ROWS BETWEEN UNBOUNDED PRECEDING AND UNBOUNDED FOLLOWING) AS k
FROM  menu m
INNER JOIN pizzeria pz ON m.pizzeria_id = pz.id
ORDER BY 1,2;

-- до создания индекса
/*
Sort  (cost=64.80..64.85 rows=19 width=96) (actual time=0.277..0.278 rows=19 loops=1)
  Sort Key: m.pizza_name, (max(pz.rating) OVER (?))
  Sort Method: quicksort  Memory: 26kB
  ->  WindowAgg  (cost=64.01..64.39 rows=19 width=96) (actual time=0.198..0.219 rows=19 loops=1)
        ->  Sort  (cost=64.01..64.06 rows=19 width=64) (actual time=0.176..0.177 rows=19 loops=1)
              Sort Key: pz.rating
              Sort Method: quicksort  Memory: 25kB
              ->  Nested Loop  (cost=0.29..63.61 rows=19 width=64) (actual time=0.074..0.087 rows=19 loops=1)
                    ->  Index Only Scan using idx_menu_unique on menu m  (cost=0.14..12.42 rows=19 width=40) (actual time=0.048..0.052 rows=19 loops=1)
                          Heap Fetches: 19
                    ->  Index Scan using pizzeria_pkey on pizzeria pz  (cost=0.15..2.69 rows=1 width=40) (actual time=0.001..0.001 rows=1 loops=19)
                          Index Cond: (id = m.pizzeria_id)
Planning Time: 0.574 ms
Execution Time: 0.458 ms
*/

CREATE INDEX idx_1 ON pizzeria (rating);

/*
  ->  WindowAgg  (cost=0.27..25.54 rows=19 width=96) (actual time=0.033..0.044 rows=19 loops=1)
        ->  Nested Loop  (cost=0.27..25.21 rows=19 width=64) (actual time=0.023..0.030 rows=19 loops=1)
              ->  Index Scan using idx_1 on pizzeria pz  (cost=0.13..12.22 rows=6 width=40) (actual time=0.012..0.013 rows=6 loops=1)
              ->  Index Only Scan using idx_menu_unique on menu m  (cost=0.14..2.15 rows=1 width=40) (actual time=0.001..0.002 rows=3 loops=6)
                    Index Cond: (pizzeria_id = pz.id)
                    Heap Fetches: 19
Planning Time: 0.251 ms
Execution Time: 0.085 ms
*/