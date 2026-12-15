# Отчёт по практике C++: сломанный инвентарь

**Студент:** Салмин Егор Борисович  
**Группа:** 24/2 (М2-01050102-1о2)  
**GitHub:** @Salmin11

## Исправленные ошибки поведения

| Ошибка | Причина | Исправление | Проверка |
|---|---|---|---|
| Отрицательное количество сохранялось в `Item` | Конструктор `Item` и `SetQuantity` записывали переданное значение без ограничения снизу | Добавлено приведение к нулю через `std::max(0, ...)` в конструкторе и `SetQuantity` | `TestItemsAndPolymorphism()`: отрицательные значения в конструкторе и `SetQuantity` становятся `0` |
| Отрицательные характеристики сохранялись в `Weapon`, `Armor`, `Potion` | Конструкторы наследников записывали `damage`, `defense`, `healing` напрямую | В списках инициализации добавлено `std::max(0, ...)` для всех трёх характеристик | `TestItemsAndPolymorphism()`: отрицательные `damage`, `defense`, `healing` превращаются в `0` |
| При вызове `Use()` через `Item*` всегда срабатывал базовый `Item::Use` | `Item::Use` не был объявлен `virtual`, а методы в наследниках не имели `override` | Добавлены `virtual` в `Item::Use` и `override` в методах `Use()` всех трёх наследников | `inventory_demo.exe` выводит `Attack:`, `Equip:`, `Drink:`; тесты `virtual dispatch weapon` и `TestItemsAndPolymorphism()` пройдены |
| `Potion::Use` увеличивал количество и возвращал `Drink:` для пустого зелья | Вместо декремента стояло увеличение количества, а ветка `0` возвращала `"Drink: "` | При `GetQuantity() <= 0` количество фиксируется на `0` и возвращается `"Empty: " + GetName()`; иначе выполняется уменьшение на `1` и возвращается `"Drink: " + GetName()` | `TestItemsAndPolymorphism()` и `TestRemoveUseAllAndClear()`: расход на 1, затем `Empty:` с сохранением `0` |
| `Inventory::Add` возвращал `true` для `nullptr` и дубликата адреса | В обеих защитных ветках возвращалось `true` вместо `false` | Заменено на `return false;` без изменения вектора `m_items` | `TestAddSizeAtAndFind()`: `nullptr` и повторный адрес отклоняются с `false`, размер не меняется, разные объекты с одинаковым именем добавляются |
| `Inventory::GetSize` завышал число объектов на 1 | Метод возвращал размер вектора с прибавлением единицы | Исправлено на `return m_items.size();` | Тесты `empty size`, `one object` и `size counts objects not quantities` |
| `Inventory::Find` возвращал первый несовпадающий предмет | В условии цикла стояло неравенство имён вместо сравнения на равенство | Заменено на `item->GetName() == name` | `TestAddSizeAtAndFind()`: точное совпадение с учётом регистра, возврат первого по порядку добавления, `nullptr` при отсутствии |
| `Inventory::Remove` всегда удалял последний элемент | Вместо удаления по индексу вызывалось `pop_back()` | Заменено на `m_items.erase(m_items.begin() + static_cast<std::ptrdiff_t>(index))` | `TestRemoveUseAllAndClear()`: удаление среднего, первого, последнего и единственного элементов сохраняет порядок остальных; неверные индексы дают `false` |
| `Inventory::Clear` не очищал инвентарь | Тело метода было пустым | Добавлен вызов `m_items.clear()` | `TestRemoveUseAllAndClear()` и `TestEmptyInventory()`: размер становится `0`, повторный вызов безопасен |

## Приведение к соглашению по стилю курса

- **Разделение самостоятельных типов по отдельным файлам (`snake_case`, `.h` / `.cpp`):** каждый класс вынесен в пару заголовок/реализация: `include/item.h` + `src/item.cpp`, `include/weapon.h` + `src/weapon.cpp`, `include/armor.h` + `src/armor.cpp`, `include/potion.h` + `src/potion.cpp`, `include/inventory.h` + `src/inventory.cpp`; демонстрация и тесты расположены в `src/main.cpp` и `src/tests.cpp`.
- **Именование методов, функций и полей:** все публичные и переопределяемые методы переведены в `PascalCase` (`GetName`, `GetQuantity`, `SetQuantity`, `GetDamage`, `GetDefense`, `GetHealing`, `Use`, `GetSize`, `At`, `Find`, `Add`, `Remove`, `UseAll`, `Clear`), свободные тестовые функции также оформлены в `PascalCase`, все нестатические поля перенесены в `private` с префиксом `m_` (`m_name`, `m_quantity`, `m_damage`, `m_defense`, `m_healing`, `m_items`), локальные переменные и параметры — в `camelCase`.
- **Форматирование и чистота кода:** использованы скобки Allman, отступ в 4 пробела, обязательные фигурные скобки для всех условий и циклов, удалены все комментарии.
## Полиморфизм и время жизни объектов

- **Полиморфизм:** благодаря `virtual` в `Item::Use()` и `override` в `Weapon`, `Armor` и `Potion` вызов `item->Use()` через указатель `Item*` (в `UseAll()` и при прямом вызове в `src/main.cpp`) динамически выбирает реализацию фактического типа объекта.
- **Невладеющая модель:** `Inventory` хранит только указатели `Item*` и не вызывает `delete`. Сами объекты создаются на стеке раньше `Inventory` и уничтожаются позже него, поэтому `Remove()` и `Clear()` убирают только указатели из вектора, а сами предметы остаются живыми и доступными.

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