-- Session 1
-- Начало транзакции и вывод уровня изоляции
begin transaction isolation level REPEATABLE READ;
SHOW TRANSACTION ISOLATION LEVEL;

-- Session 2
-- Начало транзакции и вывод уровня изоляции
begin transaction isolation level REPEATABLE READ;
SHOW TRANSACTION ISOLATION LEVEL;

-- Session 1
-- Суммирование всех рейтингов
select sum(rating) from pizzeria;

-- Session 2
-- Вставка нового значения
insert into pizzeria (id, name, rating)
values (11, 'Kazan Pizza 2', 4);

-- Фиксируем изменения
commit;

-- Session 1
-- Суммирование всех рейтингов
select sum(rating) from pizzeria;

-- Фиксируем изменения
commit;

-- Суммирование всех рейтингов
select sum(rating) from pizzeria;

-- Session 2
-- Суммирование всех рейтингов
select sum(rating) from pizzeria;