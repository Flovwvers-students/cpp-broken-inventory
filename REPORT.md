# Отчёт по практике C++: сломанный инвентарь

- **ФИО:** Арутюнян Давид
- **Ветка:** `arutyunyan-david`

## Найденные ошибки и исправления

| № | Ошибка | Причина | Исправление | Проверка |
|---|---|---|---|---|
| 1 | `Item::use()` не был виртуальным | Вызов через `Item*` всегда вызывал базовую реализацию | Добавлены `virtual` в `Item::use()` и `override` в `Weapon`, `Armor`, `Potion` | `testItemsAndPolymorphism` |
| 2 | Отрицательное `quantity` в `Item` не ограничивалось | Конструктор и `setQuantity` сохраняли значение как есть | Добавлена проверка `value < 0 ? 0 : value` | `testItemsAndPolymorphism` |
| 3 | Отрицательные `damage`, `defense`, `healing` не ограничивались | Конструкторы наследников не проверяли входные значения | Добавлено приведение отрицательных значений к `0` | `testItemsAndPolymorphism` |
| 4 | `Potion::use()` увеличивал количество вместо уменьшения | Использовался `++quantity_` | Заменено на `--quantity_` при `quantity_ > 0` | `testItemsAndPolymorphism` |
| 5 | `Potion::use()` при `0` возвращал `Drink:` | Отсутствовала ветка для пустого зелья | Возвращается `"Empty: " + name_` без изменения количества | `testItemsAndPolymorphism` |
| 6 | `Inventory::add(nullptr)` возвращал `true` | Ошибочное возвращаемое значение | Возвращается `false`, размер не меняется | `testInventoryAddSizeAtFind` |
| 7 | `Inventory::add` на дубликат адреса возвращал `true` | Ошибочное возвращаемое значение | Возвращается `false`, размер не меняется | `testInventoryAddSizeAtFind` |
| 8 | `Inventory::size()` возвращал `items_.size() + 1` | Лишнее `+ 1` | Возвращается `items_.size()` | `testInventoryAddSizeAtFind` |
| 9 | `Inventory::find` проверял `item->name() != name` | Инвертированное условие | Заменено на `item->name() == name` | `testInventoryAddSizeAtFind` |
| 10 | `Inventory::remove(index)` всегда удалял последний элемент | Использовался `items_.pop_back()` | Заменено на `items_.erase(items_.begin() + index)` | `testUseAllRemoveAndClear` |
| 11 | `Inventory::clear()` ничего не делал | Пустое тело метода | Вызывается `items_.clear()` | `testUseAllRemoveAndClear` |
| 12 | Все классы находились в одном `inventory.hpp` | Нарушение требования по разделению заголовков | Классы разнесены по `item.hpp`, `weapon.hpp`, `armor.hpp`, `potion.hpp`, `inventory.hpp` | Структура проекта |
| 13 | Недостаточное покрытие в `tests.cpp` и `main.cpp` | Проверялась только часть базовых сценариев | Добавлены проверки всех 12 пунктов требований и демонстрация вызовов через `Item*` | `ctest` |

## Модель времени жизни

`Inventory` хранит невладеющие указатели `Item*`. Все объекты (`Weapon`, `Armor`, `Potion`) создаются на стеке раньше `Inventory` и живут дольше него. Методы `remove` и `clear` удаляют только указатели из `std::vector<Item*>`, не освобождая память самих объектов.

## Сборка и тестирование

```sh
cmake -S . -B build
cmake --build build --config Debug
ctest --test-dir build -C Debug --output-on-failure
