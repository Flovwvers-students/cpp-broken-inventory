# Отчёт по практической работе C++: сломанный инвентарь

- **Студент:** Завалишин Дмитрий
- **Группа:** 33/2
- **Ветка:** `zavalishin-dmitriy`

## 1. Найденные и исправленные ошибки

1. **Отрицательное количество (`Item`):** в конструкторе и `SetQuantity` добавлена проверка `< 0` с заменой на `0`. Проверено тестами `item negative quantity clamped to 0` и `item setQuantity negative clamped to 0`.
2. **Отрицательные характеристики (`Weapon`, `Armor`, `Potion`):** урон, защита и лечение в конструкторах ограничены снизу нулём. Проверено тестами `weapon negative damage clamped`, `armor negative defense clamped` и `potion negative healing clamped`.
3. **Полиморфизм `Use()` через `Item*`:** в `Item` метод объявлен как `virtual`, в наследниках добавлен `override`. Проверено тестами `virtual dispatch weapon`, `virtual dispatch armor` и `virtual dispatch potion`.
4. **Логика `Potion::Use()`:** при `GetQuantity() == 0` возвращается `"Empty: " + GetName()`, иначе выполняется `SetQuantity(GetQuantity() - 1)` и возвращается `"Drink: " + GetName()`. Проверено тестами `potion first drink`, `potion second drink` и `potion empty message`.
5. **Проверка `nullptr` и дубликатов в `Inventory::Add`:** при `nullptr` или повторном адресе возвращается `false`, размер не меняется. Проверено тестами `add nullptr rejected` и `duplicate pointer rejected`.
6. **Поиск в `Inventory::Find`:** исправлен поиск по точному совпадению имени с учётом регистра; возвращается указатель на первый подходящий предмет или `nullptr`, если предмет не найден. Проверено тестами `empty inventory find`, `find returns first matching pointer`, `find is case-sensitive` и `find missing returns nullptr`.
7. **Удаление в `Inventory::Remove`:** добавлена проверка выхода индекса за границы вектора; удаление выполняется без освобождения памяти (`delete` не вызывается, так как инвентарь не владеет объектами) и с сохранением порядка оставшихся элементов. Проверено тестами `empty inventory remove(0)`, `remove out of range`, `remove middle element`, `order preserved after middle remove`, `removed object still alive`, `remove first element` и `remove last element`.
8. **Очистка в `Inventory::Clear`:** исправлена очистка контейнера — удаляются только указатели из вектора без вызова `delete`, повторный вызов на пустом инвентаре безопасен. Проверено тестами `empty inventory clear safe`, `clear empties inventory`, `at(0) nullptr after clear`, `objects still alive after clear` и `second clear is safe`.

## 2. Правки стиля и структуры кода

- **Разделение типов:** классы `Item`, `Weapon`, `Armor`, `Potion` и `Inventory` вынесены из общего заголовка в отдельные заголовочные и исходные файлы в `include/` и `src/`.
- **Именование операций:** методы приведены к стилю соглашения курса (PascalCase: `GetName`, `GetQuantity`, `SetQuantity`, `GetDamage`, `GetDefense`, `GetHealing`, `Use`, `Add`, `At`, `Find`, `Remove`, `Clear`, `UseAll`, `GetSize`).
- **Инкапсуляция:** поля `m_name` и `m_quantity` в `Item` закрыты в секции `private`, наследники обращаются к ним через методы базового класса.
- **Оформление тестов:** заимствуемые объекты объявляются до `Inventory`, длинные вызовы `Check(...)` перенесены по правилам кодстайла.

## 3. Команды сборки и проверки

```bash
cmake -S . -B build -DCMAKE_EXPORT_COMPILE_COMMANDS=ON
cmake --build build
./build/inventory_demo
ctest --test-dir build --output-on-failure
