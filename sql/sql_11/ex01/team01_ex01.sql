-- insert into currency values (100, 'EUR', 0.85, '2022-01-01 13:29');
-- insert into currency values (100, 'EUR', 0.79, '2022-01-08 13:29');

WITH currency_rates AS (
    SELECT 
        b.user_id,
        b.money,
        b.updated AS balance_updated,
        b.currency_id,
        c.name AS currency_name,
        COALESCE(
            (SELECT rate_to_usd 
             FROM currency c2
             WHERE c2.id = b.currency_id 
               AND c2.updated < b.updated
             ORDER BY c2.updated DESC 
             LIMIT 1),
            (SELECT rate_to_usd 
             FROM currency c2
             WHERE c2.id = b.currency_id 
               AND c2.updated > b.updated 
             ORDER BY c2.updated ASC 
             LIMIT 1)
        ) AS rate_to_usd
    FROM balance b
    JOIN (
        SELECT id, name
        FROM currency 
        GROUP BY id, name
    ) AS c ON c.id = b.currency_id
)
SELECT 
    COALESCE(u.name, 'not defined') AS name,
    COALESCE(u.lastname, 'not defined') AS lastname,
    cr.currency_name,
    (cr.money * cr.rate_to_usd) AS currency_in_usd
FROM currency_rates cr
LEFT JOIN "user" u ON u.id = cr.user_id
ORDER BY 
    name DESC,
    lastname ASC,
    currency_name ASC;
