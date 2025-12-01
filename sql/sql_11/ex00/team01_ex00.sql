 -- последний rate_to_usd для соответствующей валюты
with last_rate as (select c.id, c.name, c.rate_to_usd 
from currency as c 
join (select name, id, max(updated) as last_date from currency 
group by id, name) as lates on c.id = lates.id and c.updated = lates.last_date)
-- выводит объем всех денежных средств
select 
 coalesce(u.name, 'not defined') as name, 
 coalesce(u.lastname, 'not defined') as lastname, 
 b.type, 
 sum(money) as volume,
 coalesce(lr.name, 'not defined') as currency_name,
 coalesce(lr.rate_to_usd, 1) as last_rate_to_usd,
 (sum(money) * coalesce(lr.rate_to_usd, 1)) as total_volume_in_usd
from balance as b
 left join "user" as u on b.user_id = u.id
 left join last_rate as lr on b.currency_id = lr.id
group by 
 coalesce(u.name, 'not defined'),
    coalesce(u.lastname, 'not defined'), 
    b.type,
 lr.name,
 lr.rate_to_usd
order by 1 desc, lastname, type;
