#ifndef STR_VIEW_H
#define STR_VIEW_H

#include <stdbool.h>
#include <stddef.h>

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

#endif // STR_VIEW_IMPLEMENTATION
