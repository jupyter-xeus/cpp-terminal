/*
* cpp-terminal
* C++ library for writing multi-platform terminal applications.
*
* SPDX-FileCopyrightText: 2019-2026 cpp-terminal
*
* SPDX-License-Identifier: MIT
*/

#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "cpp-terminal/cursor.hpp"

#include "doctest/doctest.h"

TEST_CASE("Test Term::Cursor")
{
  const Term::Cursor default_cursor;
  CHECK(default_cursor.row() == 1);
  CHECK(default_cursor.column() == 1);
  CHECK(!default_cursor.empty());

  const Term::Cursor zero_cursor(Term::Position(Term::Row(0), Term::Column(0)));
  CHECK(zero_cursor.row() == 0);
  CHECK(zero_cursor.column() == 0);
  CHECK(zero_cursor.empty());

  const Term::Cursor pos_cursor(Term::Position(Term::Row(3), Term::Column(7)));
  CHECK(pos_cursor.row() == 3);
  CHECK(pos_cursor.column() == 7);
  CHECK(pos_cursor == Term::Cursor(Term::Position(Term::Row(3), Term::Column(7))));
  CHECK(pos_cursor != default_cursor);
}

TEST_CASE("Test zero-distance relative cursor movement")
{
  CHECK(Term::cursor_up(0).empty());
  CHECK(Term::cursor_down(0).empty());
  CHECK(Term::cursor_right(0).empty());
  CHECK(Term::cursor_left(0).empty());
}

TEST_CASE("Test relative cursor movement")
{
  CHECK(Term::cursor_up(1) == "\u001b[1A");
  CHECK(Term::cursor_up(5) == "\u001b[5A");
  CHECK(Term::cursor_down(1) == "\u001b[1B");
  CHECK(Term::cursor_down(5) == "\u001b[5B");
  CHECK(Term::cursor_right(1) == "\u001b[1C");
  CHECK(Term::cursor_right(5) == "\u001b[5C");
  CHECK(Term::cursor_left(1) == "\u001b[1D");
  CHECK(Term::cursor_left(5) == "\u001b[5D");
}

TEST_CASE("Test cursor_move and control sequences")
{
  CHECK(Term::cursor_move(1, 1) == "\u001b[1;1H");
  CHECK(Term::cursor_move(10, 20) == "\u001b[10;20H");
  CHECK(Term::cursor_off() == "\u001b[?25l");
  CHECK(Term::cursor_on() == "\u001b[?25h");
  CHECK(Term::cursor_position_report() == "\u001b[6n");
  CHECK(Term::clear_eol() == "\u001b[K");
}
