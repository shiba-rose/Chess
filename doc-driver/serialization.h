#pragma once

#include <nlohmann/json.hpp>
#include "../logic/types.h"

// --- enum'ы: значение <-> строка ---
// ПЕРВАЯ пара используется как значение по умолчанию,
// если в файле встретится неизвестная строка

NLOHMANN_JSON_SERIALIZE_ENUM(Color, {
    {Color::White, "White"},
    {Color::Black, "Black"},
})

NLOHMANN_JSON_SERIALIZE_ENUM(FigureType, {
    {FigureType::None,   "None"},
    {FigureType::Pawn,   "Pawn"},
    {FigureType::Knight, "Knight"},
    {FigureType::Bishop, "Bishop"},
    {FigureType::Rook,   "Rook"},
    {FigureType::Queen,  "Queen"},
    {FigureType::King,   "King"},
})

NLOHMANN_JSON_SERIALIZE_ENUM(MoveKind, {
    {MoveKind::Turn,          "Turn"},
    {MoveKind::Break,         "Break"},
    {MoveKind::EnPassant,     "EnPassant"},
    {MoveKind::ShortCastling, "ShortCastling"},
    {MoveKind::LongCastling,  "LongCastling"},
})

NLOHMANN_JSON_SERIALIZE_ENUM(MoveStatus, {
    {MoveStatus::None,      "None"},
    {MoveStatus::Check,     "Check"},
    {MoveStatus::Checkmate, "Checkmate"},
    {MoveStatus::Draw,      "Draw"},
    {MoveStatus::PQueen,    "PQueen"},
    {MoveStatus::PRook,     "PRook"},
    {MoveStatus::PKnight,   "PKnight"},
    {MoveStatus::PBishop,   "PBishop"},
})

// --- структуры: порядок важен, сначала то, что внутри ---

NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Coord,   row, col)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(Figure,  type, color)
NLOHMANN_DEFINE_TYPE_NON_INTRUSIVE(MoveRec, from, to, figure, kind, status_1, status_2)