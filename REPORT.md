# Отчёт по практике C++: сломанный инвентарь

**Студент:** Салмин Егор Борисович  
**Группа:** 24/2 (М2-01050102-1о2)  
**GitHub:** @Salmin11

## Исправленные ошибки

| Ошибка | Причина | Исправление | Проверка |
|---|---|---|---|
| Отрицательное количество сохранялось в `Item` | Конструктор `Item` и `setQuantity` записывали переданное значение без ограничения снизу | Добавлено приведение к нулю через `std::max(0, ...)` в конструкторе и `setQuantity` | `testItemsAndPolymorphism()`: отрицательные значения в конструкторе и `setQuantity` становятся `0` |
| Отрицательные характеристики сохранялись в `Weapon`, `Armor`, `Potion` | Конструкторы наследников записывали `damage`, `defense`, `healing` напрямую | В списках инициализации добавлено `std::max(0, ...)` для всех трёх характеристик | `testItemsAndPolymorphism()`: отрицательные `damage`, `defense`, `healing` превращаются в `0` |
| При вызове `use()` через `Item*` всегда срабатывал базовый `Item::use` | `Item::use` не был объявлен `virtual`, а методы в `Weapon`, `Armor`, `Potion` не имели `override` | Добавлены `virtual` в `Item::use` и `override` в методах `use()` всех трёх наследников | `inventory_demo.exe` выводит `Attack:`, `Equip:`, `Drink:`; тесты `virtual dispatch weapon` и `testItemsAndPolymorphism()` пройдены |
| `Potion::use` увеличивал количество и возвращал `Drink:` для пустого зелья | Вместо декремента стояло `++quantity_`, а ветка `quantity_ == 0` возвращала `"Drink: "` | При `quantity_ <= 0` количество фиксируется на `0` и возвращается `"Empty: " + name_`; иначе выполняется `--quantity_` и возвращается `"Drink: " + name_` | `testItemsAndPolymorphism()` и `testRemoveUseAllAndClear()`: расход на 1, затем `Empty:` с сохранением `0` |
| `Inventory::add` возвращал `true` для `nullptr` и дубликата адреса | В обеих защитных ветках стояло `return true;` вместо `return false;` | Заменено на `return false;` без изменения вектора `items_` | `testAddSizeAtAndFind()`: `nullptr` и повторный адрес отклоняются с `false`, размер не меняется, разные объекты с одинаковым именем добавляются |
| `Inventory::size` завышал число объектов на 1 | Метод возвращал `items_.size() + 1` | Исправлено на `return items_.size();` | Тесты `empty size`, `one object` и `size counts objects not quantities` |
| `Inventory::find` возвращал первый несовпадающий предмет | В условии цикла стояло `item->name() != name` вместо сравнения на равенство | Заменено на `item->name() == name` | `testAddSizeAtAndFind()`: точное совпадение с учётом регистра, возврат первого по порядку добавления, `nullptr` при отсутствии |
| `Inventory::remove` всегда удалял последний элемент | Вместо удаления по индексу вызывалось `items_.pop_back()` | Заменено на `items_.erase(items_.begin() + static_cast<std::ptrdiff_t>(index))` | `testRemoveUseAllAndClear()`: удаление среднего, первого, последнего и единственного элементов сохраняет порядок остальных; неверные индексы дают `false` |
| `Inventory::clear` не очищал инвентарь | Тело метода было пустым | Добавлен вызов `items_.clear()` | `testRemoveUseAllAndClear()` и `testEmptyInventory()`: размер становится `0`, повторный вызов безопасен |

## Полиморфизм и время жизни объектов

- **Полиморфизм:** благодаря `virtual` в `Item::use()` и `override` в `Weapon`, `Armor` и `Potion` вызов `item->use()` через указатель `Item*` (в `useAll()` и при прямом вызове в `main.cpp`) динамически выбирает реализацию фактического типа объекта.
- **Невладеющая модель:** `Inventory` хранит только указатели `Item*` и не вызывает `delete`. Сами объекты создаются на стеке раньше `Inventory` и уничтожаются позже него, поэтому `remove()` и `clear()` убирают только указатели из вектора, а сами предметы остаются живыми и доступными (продемонстрировано в `main.cpp` и проверено в `tests.cpp`).

## Сборка и результаты проверки

**Окружение:** Windows (PowerShell), CMake, GCC (`g++` GNU 16.2.0, MinGW Makefiles), стандарт C++17.

```powershell
cmake -S . -B build -G "MinGW Makefiles"
cmake --build build
.\build\inventory_demo.exe
ctest --test-dir build --output-on-failure
```

**Вывод `inventory_demo.exe`:**
```text
Attack: Sword
Equip: Shield
Drink: Health
Objects: 3
Direct Item* call: Drink: Health
Direct Item* call (empty): Empty: Health
After clear, objects: 0, sword still alive: Attack: Sword
```

**Результат `ctest`:**
```text
1/1 Test #1: inventory_tests ..................   Passed    0.12 sec
100% tests passed out of 1
```