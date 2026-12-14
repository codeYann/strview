#ifndef STR_VIEW_H
#define STR_VIEW_H

#include <stdbool.h>
#include <stddef.h>
#include <stdio.h>

/* Public API */

typedef struct
{
  const char *str;
  size_t length;
} str_view;

str_view str_view_from_cstr(const char *str);
str_view str_view_from_parts(const char *str, size_t length);
size_t str_view_length(str_view sv);
bool str_view_is_empty(str_view sv);
bool str_view_equal(str_view a, str_view b);

#endif // STR_VIEW_H

#if defined(STR_VIEW_IMPLEMENTATION)

/* Implementation */

#include <string.h>

str_view str_view_from_cstr(const char *str)
{
  if (!str) {
    return (str_view){0};
  }

  return (str_view){
      .str = str,
      .length = strlen(str),
  };
}

str_view str_view_from_parts(const char *str, size_t length)
{
  if (!str) {
    return (str_view){0};
  }

  return (str_view){
      .str = str,
      .length = length,
  };
}

size_t str_view_length(str_view sv)
{
  return sv.length;
}

bool str_view_is_empty(str_view sv)
{
  return sv.length == 0;
}

bool str_view_equal(str_view a, str_view b)
{
  if (a.length != b.length)
    return false;

  if (a.length == 0)
    return true;

  if (!a.str || !b.str)
    return false;

  return memcmp(a.str, b.str, a.length) == 0;
}

#endif // STR_VIEW_IMPLEMENTATION
