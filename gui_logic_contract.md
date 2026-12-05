# Контракт между GUI и логикой

Проект: шахматы на C++17 (GUI на FLTK через собственную обёртку).
Версия контракта: 1.3, 4 декабря 2026.

Документ описывает всё, что GUI и логика обязаны знать друг о друге. Внутреннее устройство логики описано отдельно в `logic_architecture.md`. Места, где код пока расходится с контрактом, помечены знаком ⚠ и собраны в разделе 15.

Всё, что здесь не описано, считается внутренним устройством одной из сторон, и другая сторона на него опираться не должна. Изменение любого пункта выполняется только по согласованию обоих участников (раздел 11).

---

## 1. Назначение и границы

- **Логика** хранит позицию и состояние партии, проверяет ходы по правилам, определяет шах, мат, пат и ничью.
- **GUI** отображает позицию, принимает действия пользователя и передаёт их логике. Правил игры GUI не знает.

Граница проходит по классу `Game`. GUI вызывает только `Game` и читает `Board`, `State` и `History` через `const`-ссылки. Логика ничего не знает о GUI и ничего у него не вызывает.

```
GUI ──► Game::try_move, Game::legal_moves_from
GUI ◄── MoveResult
GUI ──► Game::board(), Game::state(), Game::history()   (только чтение)
```

---

## 2. Какие файлы видит GUI

| Заголовок   | Что GUI берёт |
| ----------- | ------------- |
| `types.h`   | `Coord`, `Offset`, `Color`, `FigureType`, `Figure`, `GameStatus`, `Outcome`, `MoveResult`, `MoveKind`, `MoveStatus`, `MoveRec` |
| `Board.h`   | `Cell`, `Board` (только чтение) |
| `State.h`   | `State` (только чтение) |
| `Game.h`    | `Game` |
| `History.h` | `History` (только чтение): записи сыгранных ходов |
| `errors.h`  | типы исключений, если GUI их перехватывает |

Остальное внутреннее: `Analyzer`, `BoardManipulator`, `StateManipulator`, `Move` (`move.h`). GUI их не использует. `State.h` и `History.h` транзитивно подключают `move.h`, а `State.h` ещё объявляет `StateManipulator`: видимость этих имён не делает их частью контракта.

`Cell` входит в контракт начиная с 1.1.
`History` входит в контракт, потому что GUI строит по ней список ходов.

GUI линкуется со статической библиотекой `chess_logic`.

---

## 3. Система координат

- `(0, 0)` — левый верхний угол доски (клетка a8).
- `row` растёт вниз, `col` растёт вправо.
- Чёрные стоят в рядах 0 и 1, белые в рядах 6 и 7.
- Ферзь стоит в колонке 3 (d), король в колонке 4 (e).
- Белые пешки идут в сторону уменьшения `row`, чёрные в сторону увеличения.
- Превращение: белая пешка на `row = 0`, чёрная на `row = 7`.
- Доска не переворачивается: белые всегда рисуются снизу.

---

## 4. Общие типы

```cpp
struct Coord { int row, col; };

struct Offset { int drow, dcol; };

inline Coord operator+(Coord a, Offset b)
{
    return Coord{a.row + b.drow, a.col + b.dcol};
}

inline Coord& operator+=(Coord& a, Offset b)
{
    a.row += b.drow;
    a.col += b.dcol;
    return a;
}

inline Offset operator-(Coord a, Coord b)
{
    return Offset{a.row - b.row, a.col - b.col};
}

inline Offset operator-(Offset a, Offset b)
{
    return Offset{a.drow - b.drow, a.dcol - b.dcol};
}

inline Offset operator+(Offset a, Offset b)
{
    return Offset{a.drow + b.drow, a.dcol + b.dcol};
}

inline Offset operator*(Offset a, int b)
{
    return Offset{a.drow * b, a.dcol * b};
}

inline bool operator==(const Coord& a, const Coord& b)
{
    return (a.row == b.row) && (a.col == b.col);
}

inline bool operator!=(const Coord& a, const Coord& b)
{
    return !(a == b);
}


enum class Color      { White, Black };

enum class FigureType { None, Pawn, Knight, Bishop, Rook, Queen, King };

inline Color invert_color(Color c)
{
    return (c == Color::White) ? Color::Black : Color::White;
}

enum class MoveKind
{
    Turn, Break, EnPassant, ShortCastling, LongCastling
};

// P - Promotion ( превращение )
enum class MoveStatus
{
    Check, Checkmate, Draw, PQueen, PRook,
    PKnight, PBishop, None                          // Draw: и ничья, и пат
};

struct Figure
{
    FigureType type  = FigureType::None;
    Color      color = Color::White;           // при None игнорируется
};

inline bool operator==(const Figure& a, const Figure& b)
{
    return (a.color == b.color) && (a.type == b.type);
}

inline bool operator!=(const Figure& a, const Figure& b)
{
    return !(a == b);
}

enum class GameStatus { InProgress, Checkmate, Stalemate, Draw };

enum class Outcome
{
    // ход ПРИМЕНЁН: доска изменилась, changed_cells заполнен
    Done, Check, Checkmate, Stalemate, Draw,
    // ход НЕ применён: доска не менялась, changed_cells пуст
    NeedPromotion, Impossible
};

struct MoveResult
{
    Outcome            outcome;
    std::vector<Coord> changed_cells {};
    Coord              check_cell {0, 0};           // осмыслен только при Check: клетка короля под шахом
};

struct MoveRec                                      // запись одного хода в истории
{
    Coord from, to;
    Figure figure;
    MoveKind kind;
    MoveStatus status_1;
    MoveStatus status_2;
};
```

Пустая клетка — это клетка с `figure.type == FigureType::None`. Цвет такой фигуры не определён и читать его нельзя.

---

## 5. Доска (`Board`) и клетка (`Cell`)

```cpp
class Cell {
public:
    Figure figure;
    Coord  coord;                 // координата клетки на доске, выставляет только Board
    bool is_empty() const;
};

class Board {
public:
    Board();                                      // начальная расстановка
    Cell at(Coord c) const;                       // клетка по значению
    const std::array<Cell, 64>& cells() const;    // все клетки, для циклов

    static bool  is_inside(Coord c);
    static bool  is_inside(int index);
    static Coord coord_of(int index);             // индекс 0..63 в координату
    // изменяющие методы и index_of GUI не использует
};
```

Правила использования:

- GUI **только читает** доску. Методы изменения (`add_figure`, `delete_figure`, `clear`) для него не существуют; через `const Board&` они и не вызываются.
- `at(c)` требует `is_inside(c)`; для координаты вне доски бросает `OutOfBoardError`. `coord_of` для индекса вне 0..63 делает то же.
- Поле `Cell::coord` всегда равно позиции клетки в массиве. Менять его нельзя, и GUI не должен на него записывать.
- `Board::index_of` существует в публичной части, но является внутренней деталью. GUI им не пользуется.
- Для цикла по клеткам удобно брать координату прямо из клетки:

```cpp
for (const Cell& cell : game.board().cells()) {
    if (cell.is_empty()) continue;
    draw_figure(cell.coord, cell.figure);
}
```

---

## 6. Состояние партии (`State`)

```cpp
struct State {
    Color               current_move = Color::White;
    GameStatus          status = GameStatus::InProgress;
    std::vector<Figure> captured_figures;     // съеденные, по порядку
    // ... остальные поля (права на рокировку, взятие на проходе, счётчик) внутренние
    int                 ply_count = 0;        // сыгранные полуходы
};
```

GUI читает:

| Поле | Для чего |
|---|---|
| `current_move` | чей сейчас ход (индикатор очереди). После мата это проигравшая сторона |
| `status` | идёт ли партия и чем закончилась |
| `captured_figures` | панель съеденных фигур (цвет определяет, чья это потеря) |
| `ply_count` | при желании, счётчик ходов (полных ходов `ply_count / 2`) |

Флаги рокировки и `en_passant_target` (клетка пешки, сделавшей двойной ход) существуют в структуре, но относятся к правилам, и GUI на них не опирается.

---

## 7. Интерфейс `Game`

```cpp
class Game {
public:
    Game() = default;                                // начальная позиция, ходят белые
    Game(const Board& board, const State& state);    // готовая позиция (тесты)

    MoveResult         try_move(Coord from, Coord to,
                                FigureType promotion = FigureType::None);
    std::vector<Coord> legal_moves_from(Coord from) const;

    const Board& board() const;
    const State& state() const;
    const History& history() const;
};
```

Конструктор `Game(board, state)` берёт позицию как есть: `status` не пересчитывается, история пуста, флаги рокировки берутся из `state`. ⚠ См. 15, пункт 5.

`Game` владеет всеми данными по значению. Ссылочных и `const` полей в нём нет, поэтому объект можно присваивать: новая партия начинается присваиванием `game = Game{};`.

### 7.1 История ходов (`History`)

`history()` отдаёт `const History&`. История хранит все применённые ходы по порядку: индекс 0 это первый ход белых, индекс 1 первый ход чёрных, чётные индексы это ходы белых. В партии, начатой с начальной позиции, число записей равно `state().ply_count`.

```cpp
class History {
public:
    History();
    void    add_rec_to_history(const MoveRec& move); // вызывает только Game
    MoveRec get_last_move() const;                   // пустая история: EmptyHistoryError
};
```

⚠ **Статус реализации:** из чтения есть только `get_last_move`. Методы `empty`, `size` и `at` нужно добавить до подключения списка ходов в GUI. Без них GUI не может перечитать весь список, и правило из 10.3 невыполнимо.

### 7.2 Запись хода (`MoveRec`)

```cpp
struct MoveRec {
    Coord      from, to;      // для рокировки это ход короля
    Figure     figure;        // какая фигура ходила (при превращении пешка)
    MoveKind   kind;
    MoveStatus status_1;
    MoveStatus status_2;
};
```

| `kind` | Значение |
|---|---|
| `Turn` | обычный ход без взятия (в том числе превращение без взятия) |
| `Break` | ход со взятием (в том числе превращение со взятием) |
| `EnPassant` | взятие на проходе |
| `ShortCastling` | короткая рокировка |
| `LongCastling` | длинная рокировка |

Что лежит в `status_1`, `status_2`:

| Ситуация после хода | `status_1` | `status_2` |
|---|---|---|
| ничего особенного | `None` | `None` |
| шах | `Check` | `None` |
| превращение | `PQueen` / `PRook` / `PBishop` / `PKnight` | `None` |
| превращение с шахом | `P*` | `Check` |
| мат | `Checkmate` | `None` |
| пат или ничья | `Draw` | `None` |

⚠ Если превращение даёт мат, пат или ничью, значение `P*` не записывается: выбранную фигуру из записи не узнать.

Пат и ничья в записи не различаются. Такой ход всегда последний в партии, поэтому GUI различает их по `state().status`.

Съеденная фигура в `MoveRec` не хранится; список съеденных берётся из `state().captured_figures`.

`Move` (`move.h`) это внутренняя структура логики, GUI её не читает.

### 7.3 Нотация ходов в GUI

Строка хода строится по `MoveRec`: `figure` `from` `kind` `to` `status_1` `status_2`.

- `figure`: картинка фигуры с цветом
- `from`, `to`: клетки (e2, e4). Буква `'a' + col`, цифра `8 - row`
- `kind`:
    - `Turn`: `-`
    - `Break`, `EnPassant`: `x`
    - `ShortCastling`: `O-O`, `LongCastling`: `O-O-O` (вместо `from` и `to`)
- `status_1`, `status_2`:
    - превращение: `=Q`, `=R`, `=B`, `=N` (конь это `N`, `K` занята королём)
    - `Check`: `+`
    - `Checkmate`: `#`
    - `Draw`: `½ - ½`; если `state().status == Stalemate`, то `-` (пат)
    - `None`: ничего

---

## 8. Предусловия вызовов (ответственность GUI)

Нарушение предусловия — ошибка в коде GUI, а не пользовательский сценарий. GUI обязан соблюдать все предусловия, даже те, которые логика пока не проверяет.

### 8.1 `legal_moves_from(from)`

| Предусловие | Что делает код сейчас при нарушении |
|---|---|
| `from` внутри доски | `OutOfBoardError` |
| партия идёт | ⚠ не проверяется, исключения нет |
| на `from` стоит фигура | ⚠ пустой список |
| цвет фигуры равен `state().current_move` | ⚠ пустой список |

Кроме того, `InvalidPositionError` бросается, если позиция невозможна: нет короля или король соперника под шахом при нашем ходе.

### 8.2 `try_move(from, to, promotion)`

| Предусловие | Что делает код сейчас при нарушении |
|---|---|
| `from` и `to` внутри доски | `OutOfBoardError` |
| `promotion` не равен `King` и `Pawn` | `ImposibleTypeFigureError` |
| партия идёт | `GameStatusError` |
| на `from` стоит фигура | `FigureNotFoundError` |
| цвет фигуры равен `state().current_move` | ⚠ возвращает `Impossible` |
| при `promotion != None` на `from` стоит пешка | `ImposibleTypeFigureError` |
| при `promotion != None` `to` на последнем ряду (0 для белых, 7 для чёрных) | `InvalidPositionError` |

### 8.3 Что GUI проверяет у себя до вызова

- Клик по пустой клетке или по фигуре соперника, когда выбранной клетки нет, до логики не доходит.
- После `Checkmate`, `Stalemate`, `Draw` логика больше не вызывается: партия остановлена.

### 8.4 errors.h

```cpp
struct ChessError : std::runtime_error {
    using std::runtime_error::runtime_error;
};

struct OutOfBoardError          : ChessError { using ChessError::ChessError; };
struct InvalidPositionError     : ChessError { using ChessError::ChessError; };
struct MoveNotFoundError        : ChessError { using ChessError::ChessError; };  // наружу из Game не выходит
struct EmptyHistoryError        : ChessError { using ChessError::ChessError; };
struct FigureNotFoundError      : ChessError { using ChessError::ChessError; };
struct ImposibleTypeFigureError : ChessError { using ChessError::ChessError; };
struct GameStatusError          : ChessError { using ChessError::ChessError; };
```

---

## 9. Результат `try_move`

### 9.1 Исходы

| Outcome         | Ход применён | `changed_cells` | `check_cell`                |
| --------------- | ------------ | --------------- | --------------------------- |
| `Done`          | да           | заполнен        | не читать                   |
| `Check`         | да           | заполнен        | клетка короля под шахом     |
| `Checkmate`     | да           | заполнен        | не читать (см. вопрос 12.1) |
| `Stalemate`     | да           | заполнен        | не читать                   |
| `Draw`          | да           | заполнен        | не читать                   |
| `NeedPromotion` | **нет**      | пуст ⚠          | не читать                   |
| `Impossible`    | **нет**      | пуст            | не читать                   |

### 9.2 Гарантии логики

- При `NeedPromotion` и `Impossible` доска и `State` **не менялись**, `changed_cells` пуст. ⚠ Сейчас при `NeedPromotion` код заполняет `changed_cells` двумя клетками, хотя доска не меняется (15, пункт 1).
- `changed_cells` содержит **все** клетки, содержимое которых изменилось. У обычного хода их две, у рокировки четыре, у взятия на проходе три. **GUI не должен рассчитывать на ровно две клетки**: он перебирает вектор и перерисовывает каждую клетку по актуальному содержимому `game.board()`.
- После применённого хода очередь уже переключена. После `Checkmate` `current_move` указывает на проигравшего, а победитель — противоположная сторона.
- После `Checkmate`, `Stalemate`, `Draw` статус в `State` уже равен соответствующему значению.
- В историю добавляется ровно одна запись на каждый применённый ход, до возврата из `try_move`. При `NeedPromotion` и `Impossible` история не меняется.
- Если ход одновременно даёт мат, пат или ничью, возвращается именно этот исход, а не `Check`.
- Ничья (`Draw`) наступает на 300-м полуходе или когда остались только два короля, либо два короля и один слон или конь.
- `legal_moves_from` возвращает только реально допустимые клетки: ходы, после которых свой король остался бы под шахом, в список не входят. Пустой список возможен (фигура связана или стоит шах) и является нормой.

### 9.3 Реакция GUI

| Outcome | Действие |
|---|---|
| `Done` | перерисовать `changed_cells`, снять выделение и подсветку |
| `Check` | то же, плюс подсветить короля в `check_cell` |
| `Checkmate` | перерисовать, показать мат (победитель — сторона, противоположная `current_move`), остановить партию |
| `Stalemate` | перерисовать, показать пат, остановить партию |
| `Draw` | перерисовать, показать «Ничья», остановить партию |
| `NeedPromotion` | показать диалог выбора фигуры и повторить `try_move` с `promotion` |
| `Impossible` | снять выделение и подсветку; если на кликнутой клетке стоит своя фигура, выбрать её и запросить `legal_moves_from` |

`Impossible` — штатный сброс, а не ошибка. Логика не передаёт через него никаких данных.

### 9.4 Протокол превращения пешки

1. GUI вызывает `try_move(from, to)` без `promotion`.
2. Логика видит пешку на последнем ряду и возвращает `NeedPromotion`. Ничего не меняется.
3. GUI показывает диалог и вызывает `try_move(from, to, выбранная_фигура)`.
4. Допустимые фигуры: `Queen`, `Rook`, `Bishop`, `Knight`.

### 9.5 Типичный сценарий клика

```
клик по клетке c
├─ нет выбранной клетки
│    └─ на c своя фигура → выбрать, подсветить legal_moves_from(c)
└─ выбрана клетка s
     └─ try_move(s, c)
          ├─ Done, Check, Checkmate, Stalemate, Draw → перерисовать changed_cells
          ├─ NeedPromotion                          → диалог, повторный вызов
          └─ Impossible                             → сбросить; если на c своя фигура, выбрать её
```

---

## 10. Правила ответственности

### 10.1 Что хранит GUI

Выбранную клетку, список подсвеченных ходов, перетаскиваемую фигуру, диалоги, меню, анимации. Логика об этом ничего не знает.

### 10.2 Что хранит логика

Расположение фигур, очередь, статус партии, съеденные фигуры, служебное состояние правил.

### 10.3 Доступ к данным

- `game.board()` и `game.state()` возвращают только `const`-ссылки. Изменить доску или состояние GUI не может.
- GUI не хранит собственную копию доски: при каждой отрисовке читает `game.board()`.
- Список ходов GUI строит из `game.history()` и не хранит собственную копию. После `game = Game{};` история пуста, список нужно перечитать.
- Если вид доски хранит ссылку на `Board`, она остаётся верной, пока жив тот же объект `Game`. Поэтому новая партия делается присваиванием `game = Game{};`, а не созданием нового объекта через `new` или `unique_ptr`.

### 10.4 Единый обработчик результата

Реакция на `MoveResult` оформляется **одной функцией**, принимающей результат. Тогда реакцию на любой исход можно проверить, собрав `MoveResult` вручную, не вызывая логику.

### 10.5 Новая партия и меню

Целиком сторона GUI: `game = Game{};`. Отмены хода и режима расстановки в проекте нет.

---

## 11. Изменение контракта

- Файлы `types.h`, `Board.h`, `State.h`, `Game.h` общие. Любое изменение сначала обсуждается, потом вносится.
- Изменение, которое ломает код другой стороны (тип возврата, имя поля, значение исхода), выполняется только с уведомлением и записью в журнал ниже.
- Добавление новых значений в `Outcome` меняет контракт: GUI обязан обработать каждое значение.

### Журнал изменений

| Дата | Версия | Изменение |
|---|---|---|
| 2026-11-28 | 1.0 | Первая редакция. Включает: `Board::at` возвращает `Cell`, `cells()` отдаёт `std::array<Cell, 64>`, у `Cell` есть `coord` |
| 2026-11-28 | 1.1 | В контракт добавлены `History` и `Move`: GUI показывает список ходов. Новый метод `Game::history()`, новые гарантии записи в историю |
| 2026-12-04 | 1.3 | Приведено к коду. **Ломающее:** запись истории теперь `MoveRec` вместо `Move`, `Move` стала внутренней; убран `set_history`. Добавлены `MoveStatus`, `add_rec_to_history`. Уточнены исключения, нотация, условия ничьей. Заглушка снята. Расхождения кода с контрактом вынесены в раздел 15 |

---

## 12. Открытые вопросы

1. **`check_cell` при `Checkmate`.** Подсвечивать ли короля при мате. Предложение: заполнять `check_cell` и для `Check`, и для `Checkmate`. Сейчас заполняется только для `Check`.
2. **Превращение с матом или ничьей в записи хода.** Предложение: добавить в `MoveRec` поле `promoted_to` (`FigureType`, `None` если превращения не было) и убрать `P*` из `MoveStatus`.
3. **Пат в `MoveStatus`.** Оставить различие через `state().status` или добавить `MoveStatus::Stalemate`.
4. **Реализация `History`.** Добавить `empty`, `size`, `at`. Запись хода в `try_move` уже есть.
5. **Нарушения предусловий** (8.1, 8.2). Добавить недостающие исключения в код или смягчить контракт.
6. **Ориентация доски.** Решено рисовать белых снизу без переворота; пересмотреть, если появится режим игры двух людей за одним экраном.

---

## 13. Заглушка логики

Настоящий `Game.cpp` написан и входит в `chess_logic`, поэтому заглушка больше не нужна. Если GUI писался на заглушке, при переходе нужно учесть:

- список ходов строится по `MoveRec` (7.2), а не по прежней структуре `Move`;
- до исправления пункта 1 раздела 15 при `NeedPromotion` не опираться на пустоту `changed_cells`.

Реакции на исходы по-прежнему можно проверять, собирая `MoveResult` вручную и передавая в единый обработчик (10.4). Блокировка партии проверяется через `Game(board, state)` с `status`, отличным от `InProgress`.

---

## 14. Чек-лист интеграции

- [ ] Сборка проходит в Debug и Release; нарушения контракта в логике проверяются исключениями, а не `assert`.
- [ ] GUI подключает только заголовки из раздела 2.
- [ ] Перед `legal_moves_from` проверены: своя фигура, партия идёт.
- [ ] `changed_cells` обрабатывается циклом, а не как пара клеток.
- [ ] Для `NeedPromotion` реализован диалог и повторный вызов.
- [ ] Для `Impossible` реализован сброс выделения и повторный выбор своей фигуры.
- [ ] Все исходы из таблицы 9.1 обрабатываются единой функцией.
- [ ] После `Checkmate`, `Stalemate`, `Draw` вызовы логики прекращены.
- [ ] GUI не изменяет `Board` и `State`.
- [ ] Новая партия делается присваиванием `game = Game{};`.
- [ ] Список ходов строится по `game.history()`, собственного списка GUI не хранит.
- [ ] Список обновляется после каждого применённого хода и сбрасывается при новой партии.
- [ ] GUI читает `MoveRec` (7.2) и не обращается к `Move`.

---

## 15. Расхождения кода с контрактом (на 2026-12-04)

Пункты 1, 3, 4 (для мата) и 5 подтверждены тестовым прогоном, пункты 2 и 6 видны по коду и сборке.

| № | Что не так | Где | Влияние на GUI | Как поправить |
|---|---|---|---|---|
| 1 | `NeedPromotion` возвращается с непустым `changed_cells` | `Game::try_move` | нарушена гарантия 9.2 | `return MoveResult{Outcome::NeedPromotion};` |
| 2 | Нет `History::empty`, `size`, `at` | `History` | список ходов целиком не прочитать | добавить `const`-методы |
| 3 | `legal_moves_from` не бросает исключения (кроме выхода за доску); `try_move` фигурой соперника даёт `Impossible` | `Game`, `Analyzer` | ошибки GUI проходят незаметно | проверки в начале методов `Game` |
| 4 | Превращение с матом, пат или ничьей теряет `P*` | `Analyzer::get_move_status` | нет `=Q` в записи | см. вопрос 12.2 |
| 5 | Рокировка проверяет только флаги, а не наличие короля и ладьи на местах. В позиции из `Game(board, state)` предлагается рокировка без ладей, а король у края даёт `OutOfBoardError` | `is_castling_by_type` | только тесты и готовые позиции | проверять клетки e и a/h своего ряда |
| 6 | `Analyzer.h` подключает `"board.h"` и `"state.h"`, а файлы называются `Board.h`, `State.h` | `Analyzer.h` | сборка падает в системах, где регистр имён важен (Linux) | исправить регистр |
