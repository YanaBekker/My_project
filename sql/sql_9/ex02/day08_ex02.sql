-- Session 1
-- Начало транзакции и вывод уровня изоляции
begin transaction isolation level REPEATABLE READ;
SHOW TRANSACTION ISOLATION LEVEL;

-- Session 2
-- Начало транзакции и вывод уровня изоляции
begin transaction isolation level REPEATABLE READ;
SHOW TRANSACTION ISOLATION LEVEL;

-- Session 1
-- Проверяем рейтинг для "Pizza Hut"
select rating from pizzeria where name = 'Pizza Hut';

-- Session 2
-- Проверяем рейтинг для "Pizza Hut"
select rating from pizzeria where name = 'Pizza Hut';

-- Session 1
-- Изменяем рейтинг для "Pizza Hut"
update pizzeria
set rating = 4 where name = 'Pizza Hut';

-- Session 2
-- Изменяем рейтинг для "Pizza Hut"
update pizzeria
set rating = 3.6 where name = 'Pizza Hut';
-- Зависло...

-- Session 1
-- Фиксируем изменения
commit;

-- Session 2
-- Фиксируем изменения
-- ERROR:  could not serialize access due to concurrent update
commit;
-- Вызвался rollback

-- Session 1
-- Проверяем рейтинг для "Pizza Hut"
select rating from pizzeria where name = 'Pizza Hut';

-- Session 2
-- Проверяем рейтинг для "Pizza Hut"
select rating from pizzeria where name = 'Pizza Hut';