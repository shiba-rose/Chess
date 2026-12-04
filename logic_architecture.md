# Карта логики (`chess_logic`)

Состояние кода на 4 декабря 2026. Внешний интерфейс описан в `gui_logic_contract.md`, здесь внутреннее устройство.

Диаграммы написаны на Mermaid: они отображаются на GitHub и в редакторах с поддержкой Mermaid.

---

## 1. Общая схема

```mermaid
flowchart TD
    GUI["GUI (FLTK)"] --> Game

    subgraph chess_logic
        Game["Game<br/>фасад, порядок действий"]
        Analyzer["Analyzer<br/>правила, только читает"]
        SM["StateManipulator<br/>меняет State"]
        BM["BoardManipulator<br/>меняет Board"]
        Board["Board / Cell<br/>позиция"]
        State["State<br/>состояние партии"]
        History["History<br/>записи MoveRec"]
    end

    Game -->|"проверить ход, статус"| Analyzer
    Game -->|"применить ход"| BM
    Game -->|"обновить состояние"| SM
    Game -->|"добавить запись"| History
    SM -->|"статус партии"| Analyzer
    SM -->|"ход на копии доски"| BM
    Analyzer -->|"пробные ходы на копии"| BM
    Analyzer -->|"расчёт статуса хода"| SM
    BM --> Board
    SM --> State
    Analyzer -.->|читает| Board
    Analyzer -.->|читает| State
```

`Game` владеет `Board`, `State` и `History` по значению. `Analyzer`, `BoardManipulator`, `StateManipulator` это пространства имён с функциями без собственного изменяемого состояния.

`Analyzer` и `StateManipulator` зависят друг от друга: `update_state` вызывает `get_game_status`, а `get_move_status` вызывает `update_state`. Бесконечной рекурсии нет, потому что `get_game_status` до `update_state` не доходит.

---

## 2. Файлы и ответственность

| Файлы | Что внутри | Отвечает за | Меняет |
|---|---|---|---|
| `types.h` | `Coord`, `Offset`, `Figure`, перечисления, `MoveResult`, `MoveRec` | общие типы | |
| `errors.h` | `ChessError` и наследники | исключения | |
| `move.h` | `Move` | внутреннее описание хода | |
| `Board.h/.cpp` | `Cell`, `Board` | 64 клетки, индексы и координаты | себя |
| `State.h`, `State.cpp` | `State`, `StateManipulator` | очередь, статус, права на рокировку, взятие на проходе, счётчик | `State` |
| `BoardManipulator.h/.cpp` | `apply`, `get_changed_cells` | перестановка фигур, разница двух досок | `Board` |
| `Analyzer.h/.cpp` | правила | допустимые ходы, шах, мат, пат, ничья | ничего (только копии) |
| `History.h/.cpp` | `History` | список `MoveRec` | себя |
| `Game.h/.cpp` | `Game` | предусловия, порядок вызовов, сборка результата | всё своё |
| `CMakeLists.txt` | цель `chess_logic` | статическая библиотека | |

---

## 3. Две структуры хода

| | `Move` (`move.h`) | `MoveRec` (`types.h`) |
|---|---|---|
| Назначение | как изменить доску | что показать в истории |
| Поля | `from`, `to`, `enpassant`, `kind`, `promotion` | `from`, `to`, `figure`, `kind`, `status_1`, `status_2` |
| Кто создаёт | `Analyzer` (`promotion` дописывает `Game`) | `Game` после применения хода |
| Кто читает | `BoardManipulator`, `StateManipulator` | GUI |

`Move::enpassant` это клетка снимаемой пешки, а `Move::to` клетка, куда встаёт атакующая.

---

## 4. Путь одного хода: `Game::try_move`

```mermaid
flowchart TD
    A["try_move(from, to, promotion)"] --> B{"предусловия"}
    B -->|нарушены| X["исключение"]
    B -->|в порядке| C["Analyzer::get_correct_move"]
    C -->|MoveNotFoundError| I["Impossible"]
    C --> D["копии old_board, old_state"]
    D --> E{"пешка на последнем ряду<br/>и promotion == None?"}
    E -->|да| P["NeedPromotion<br/>ничего не меняется"]
    E -->|нет| F["BoardManipulator::apply(board_)"]
    F --> G["StateManipulator::update_state<br/>(old_board, state_, move)"]
    G --> H["get_changed_cells(old_board, board_)"]
    H --> J["Analyzer::get_move_status<br/>(old_board, old_state, move)"]
    J --> K["History::add_rec_to_history"]
    K --> L{"state_.status"}
    L -->|Checkmate, Stalemate, Draw| M["соответствующий Outcome"]
    L -->|InProgress| N{"есть Check в статусах?"}
    N -->|да| O["Check + check_cell"]
    N -->|нет| Q["Done"]
```

Важно: `update_state` и `get_move_status` получают доску **до** хода и сами применяют его на копии.

---

## 5. Как считаются допустимые ходы

`legal_moves_from` → `Analyzer::get_legal_moves` → три слоя, каждый строится поверх предыдущего.

```mermaid
flowchart TD
    L1["1. get_clean_board_moves<br/>лучи по пустой доске"] --> L2["2. get_with_collisions_moves<br/>преграды и взятия"]
    L2 --> L3["3. get_with_logic_moves<br/>+ рокировка, + взятие на проходе"]
    L3 --> F["фильтр: применить на копии,<br/>отбросить, если свой король под шахом"]
    F --> R["vector&lt;Move&gt;"]
```

**Слой 1: геометрия.** Для каждой фигуры строятся лучи (`Ray`). Направления лежат в таблице `Directions`; слон, ладья и ферзь идут до 7 клеток, конь и король на 1. Пешка обрабатывается отдельно.

| Тип луча | Поведение |
|---|---|
| `Simple` | идёт до первой фигуры, чужую берёт |
| `OnlyTurn` | ход пешки вперёд, только по пустым клеткам |
| `OnlyBreak` | диагональ пешки, только при чужой фигуре |

**Слой 2: коллизии.** Лучи обрезаются по реальной доске, ход получает `kind` = `Turn` или `Break`.

**Слой 3: правила.**

- Сначала проверка позиции: если король соперника под шахом, бросается `InvalidPositionError`.
- Пустая клетка или чужая фигура дают пустой список.
- Королю добавляется рокировка (`is_castling_by_type`): король и нужная ладья не ходили, король не под шахом, две клетки его пути не атакованы и пусты; для длинной ещё пуста клетка рядом с ладьёй.
- Пешке добавляется взятие на проходе (`is_enpassant`): `en_passant_target` стоит в том же ряду в соседней колонке.
- Все ходы проходят фильтр на шах своему королю.

---

## 6. Атака, шах и конец партии

```mermaid
flowchart TD
    GS["get_game_status"] --> CM{"is_checkmate<br/>шах и нет ходов"}
    CM -->|да| R1["Checkmate"]
    CM -->|нет| SM{"is_stalemate<br/>нет ходов"}
    SM -->|да| R2["Stalemate"]
    SM -->|нет| DR{"is_draw"}
    DR -->|да| R3["Draw"]
    DR -->|нет| R4["InProgress"]
```

Как проверяется шах. Её использует `is_checkmate`, а также фильтр ходов из раздела 5:

```mermaid
flowchart LR
    CHK["is_in_check_by_color<br/>найти своего короля"] -->|вызывает| ATT["is_cell_attack<br/>атакована ли его клетка"]
    ATT -->|вызывает| COL["get_with_collisions_moves<br/>для всех фигур соперника"]
```

- **`is_cell_attack`**: на копии доски в проверяемую клетку ставится ферзь защищающейся стороны, затем ищется ход `Break` в эту клетку. Так учитывается и диагональное взятие пешки по пустой клетке.
- Атака считается по слою 2, а не по слою 3, поэтому проверка шаха не зацикливается.
- **`is_stalemate`** означает «у текущего игрока нет ни одного хода»; мат это то же самое плюс шах.
- **`is_draw`**: `ply_count >= 300`, либо на доске только два короля, либо два короля и один слон или конь.

---

## 7. Что обновляет `update_state`

1. `ply_count += 1`.
2. Флаги рокировки: если на исходной клетке короля или ладьи больше нет этой фигуры, флаг становится `true` и назад не сбрасывается. Так учитывается и взятие ладьи.
3. `captured_figures`: при `Break` и `EnPassant`.
4. `en_passant_target`: сбрасывается в `{-1, -1}`; после двойного хода пешки равен клетке этой пешки.
5. `current_move` переключается.
6. `status = Analyzer::get_game_status(...)`.

---

## 8. Как применяется ход (`BoardManipulator::apply`)

| `kind` | Действия |
|---|---|
| `Turn`, `Break` | переставить фигуру; если задано `promotion`, заменить её |
| `EnPassant` | переставить пешку, удалить фигуру на `enpassant` |
| `ShortCastling` | ладья с колонки 7 на 5, затем король |
| `LongCastling` | ладья с колонки 0 на 3, затем король |

`get_changed_cells` сравнивает две доски по всем 64 клеткам, поэтому отдельной логики для рокировки и взятия на проходе не требует.

---

## 9. Исключения внутри логики

| Исключение | Кто бросает | Где ловится |
|---|---|---|
| `OutOfBoardError` | `Board`, `Game::try_move` | не ловится |
| `FigureNotFoundError` | `find_first_figure`, `Game::try_move` | в `is_in_check_by_color` превращается в `InvalidPositionError` |
| `InvalidPositionError` | `Analyzer`, `Game::try_move` | не ловится |
| `MoveNotFoundError` | `get_correct_move` | `Game::try_move`, даёт `Impossible` |
| `ImposibleTypeFigureError` | `Game::try_move`, `get_move_status` | не ловится |
| `GameStatusError` | `Game::try_move` | не ловится |
| `EmptyHistoryError` | `History::get_last_move` | не ловится |


