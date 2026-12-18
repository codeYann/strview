#include <stdbool.h>
#define STR_VIEW_IMPLEMENTATION
#include "str_view.h"
#include <assert.h>
#include <stdlib.h>
#include <string.h>

static void test_str_view_from_cstr(void)
{

  /* NULL Input */
  str_view view = str_view_from_cstr(NULL);

  assert(view.str == NULL);
  assert(view.length == 0);

  /* Common Input */
  const char *str = "Hello, World";
  view = str_view_from_cstr(str);

  assert(view.str == str);
  assert(view.length == 12);
  assert(view.length == strlen(str));

  /* Empty Input */
  view = str_view_from_cstr("");

  assert(view.str != NULL);
  assert(view.length == 0);
}

static void test_str_view_from_parts(void)
{
  /* NULL Input */
  str_view view = str_view_from_parts(NULL, 15);

  assert(view.str == NULL);
  assert(view.length == 0);

  /* Common Input */
  const char *str = "Hello, World";
  view = str_view_from_parts(str, 2);

  assert(view.str == str);
  assert(view.length == 2);

  const char buffer[] = {'H', 'e', 'l', 'l', 'o'};
  view = str_view_from_parts(buffer, sizeof(buffer));

  assert(view.str == buffer);
  assert(view.length == sizeof(buffer));
  assert(view.length == 4 + 1); // include \0

  /* Zero length */

  view = str_view_from_parts(str, 0);

  assert(view.str == str);
  assert(view.length == 0);
}

static void test_str_view_length(void)
{
  str_view view = str_view_from_cstr("Hello");
  assert(str_view_length(view) == 5);

  view = str_view_from_parts("Hello", 3);
  assert(str_view_length(view) == 3);

  view = str_view_from_cstr(NULL);
  assert(str_view_length(view) == 0);

  view = str_view_from_parts("World", 0);
  assert(str_view_length(view) == 0);
}

static void test_str_view_is_empty(void)
{

  str_view view = str_view_from_cstr(NULL);
  assert(str_view_is_empty(view) == true);

  view = str_view_from_cstr("Hello");
  assert(str_view_is_empty(view) == false);
}

static void test_str_view_equal(void)
{

  str_view a, b;

  a = str_view_from_cstr("AB");
  b = str_view_from_cstr("B");
  assert(str_view_equal(a, b) == false);

  a = str_view_from_cstr(NULL);
  b = str_view_from_parts("Mundo", 15);
  assert(str_view_equal(a, b) == false);

  a = str_view_from_cstr(NULL);
  b = str_view_from_cstr(NULL);
  assert(str_view_equal(a, b) == true);

  a = str_view_from_cstr(NULL);
  b = str_view_from_parts("OI", 0);
  assert(str_view_equal(a, b) == true);

  a = str_view_from_cstr("Hello");
  b = str_view_from_cstr("Hello");
  assert(str_view_equal(a, b) == true);

  a = str_view_from_cstr("Hello");
  b = str_view_from_cstr("hello");
  assert(str_view_equal(a, b) == false);
}

static void test_str_view_starts_with(void)
{
  str_view sv;
  str_view prefix;

  sv = str_view_from_cstr("Hello");
  prefix = str_view_from_cstr(NULL);
  assert(str_view_starts_with(sv, prefix) == true); // 0 length prefix

  sv = (str_view){NULL, 10};
  prefix = (str_view){NULL, 15};
  assert(str_view_starts_with(sv, prefix) == false);

  sv = str_view_from_cstr("Hello");
  prefix = str_view_from_cstr("Hello W");
  assert(str_view_starts_with(sv, prefix) == false);

  sv = str_view_from_cstr("Hello");
  prefix = str_view_from_cstr("He");
  assert(str_view_starts_with(sv, prefix) == true);
}

static void test_str_view_ends_with(void)
{
  str_view sv;
  str_view suffix;

  sv = str_view_from_cstr("Hello");
  suffix = str_view_from_cstr(NULL);
  assert(str_view_ends_with(sv, suffix) == true); // 0 length suffix

  sv = (str_view){NULL, 10};
  suffix = (str_view){NULL, 15};
  assert(str_view_ends_with(sv, suffix) == false);

  sv = str_view_from_cstr("Hello");
  suffix = str_view_from_cstr("Hello W");
  assert(str_view_ends_with(sv, suffix) == false);

  sv = str_view_from_cstr("Hello");
  suffix = str_view_from_cstr("llo");
  assert(str_view_ends_with(sv, suffix) == true);
}

static void test_str_view_trim_start(void)
{
  str_view view = str_view_from_cstr(NULL);
  str_view_trim_start(&view);

  assert(view.length == 0);
  assert(view.str == NULL);

  view = str_view_from_parts("Mundo", 5);
  str_view_trim_start(&view);

  assert(view.length == 5);
  assert(memcmp(view.str, "Mundo", view.length) == 0);

  view = str_view_from_cstr("   Hello");
  str_view_trim_start(&view);

  assert(view.length == 5);
  assert(memcmp(view.str, "Hello", view.length) == 0);
}

static void test_str_view_trim_end(void)
{
  str_view view = str_view_from_cstr(NULL);
  str_view_trim_end(&view);

  assert(view.length == 0);
  assert(view.str == NULL);

  view = str_view_from_cstr("Hello   ");
  str_view_trim_end(&view);

  assert(view.length == 5);
  assert(memcmp(view.str, "Hello", view.length) == 0);
}

static void test_str_view_trim(void)
{

  str_view view = str_view_from_cstr("   HI   ");
  str_view_trim(&view);

  assert(view.length == 2);
  assert(memcmp(view.str, "HI", view.length) == 0);
}

static void test_str_view_chop_left(void)
{
  str_view view = str_view_from_cstr("Hello");
  str_view_chop_left(&view, 15);

  assert(view.length == 0);
  assert(memcmp(view.str, "", view.length) == 0);

  view = str_view_from_cstr("World");
  str_view_chop_left(&view, 2);

  assert(view.length == 3);
  assert(memcmp(view.str, "rld", view.length) == 0);
}

static void test_str_view_chop_right(void)
{
  str_view view = str_view_from_cstr("Hello");
  str_view_chop_right(&view, 15);

  assert(view.length == 0);
  assert(memcmp(view.str, "", view.length) == 0);

  view = str_view_from_cstr("Hello");
  str_view_chop_right(&view, 3);

  assert(view.length == 2);
  assert(memcmp(view.str, "He", view.length) == 0);
}

int main(void)
{
  test_str_view_from_cstr();
  test_str_view_from_parts();
  test_str_view_length();
  test_str_view_is_empty();
  test_str_view_equal();
  test_str_view_starts_with();
  test_str_view_ends_with();
  test_str_view_trim_start();
  test_str_view_trim_end();
  test_str_view_trim();
  test_str_view_chop_left();
  test_str_view_chop_right();
  return EXIT_SUCCESS;
}
