-- Session 1
-- Начало транзакции и вывод уровня изоляции
begin TRANSACTION ISOLATION LEVEL SERIALIZABLE;
SHOW TRANSACTION ISOLATION LEVEL;

-- Session 2
-- Начало транзакции и вывод уровня изоляции
begin TRANSACTION ISOLATION LEVEL SERIALIZABLE;
SHOW TRANSACTION ISOLATION LEVEL;

-- Session 1
-- Проверяем рейтинг для "Pizza Hut"
select rating from pizzeria where name = 'Pizza Hut';

-- Session 2
-- Изменяем рейтинг для "Pizza Hut"
update pizzeria
set rating = 3.0 where name = 'Pizza Hut';

-- Фиксируем изменения
commit;

-- Session 1
-- Проверяем рейтинг для "Pizza Hut"
select rating from pizzeria where name = 'Pizza Hut';

-- Фиксируем изменения
commit;

-- Проверяем рейтинг для "Pizza Hut"
select rating from pizzeria where name = 'Pizza Hut';

-- Session 2
-- Проверяем рейтинг для "Pizza Hut"
select rating from pizzeria where name = 'Pizza Hut';