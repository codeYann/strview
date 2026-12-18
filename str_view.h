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
bool str_view_equal(str_view a, str_view b);
bool str_view_starts_with(str_view sv, str_view prefix);
bool str_view_ends_with(str_view sv, str_view suffix);
void str_view_trim_start(str_view *sv);
void str_view_trim_end(str_view *sv);
void str_view_trim(str_view *sv);
void str_view_chop_left(str_view *sv, size_t n);
void str_view_chop_right(str_view *sv, size_t n);

#endif // STR_VIEW_H

#if defined(STR_VIEW_IMPLEMENTATION)

/* Implementation */

#include <ctype.h>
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

bool str_view_starts_with(str_view sv, str_view prefix)
{
  if (prefix.length == 0)
    return true;

  if (!sv.str || !prefix.str)
    return false;

  if (prefix.length > sv.length)
    return false;

  return memcmp(sv.str, prefix.str, prefix.length) == 0;
}

bool str_view_ends_with(str_view sv, str_view suffix)
{
  if (suffix.length == 0)
    return true;

  if (!sv.str || !suffix.str)
    return false;

  if (suffix.length > sv.length)
    return false;

  return memcmp(sv.str + (sv.length - suffix.length), suffix.str,
                suffix.length) == 0;
}

void str_view_trim_start(str_view *sv)
{
  if (!sv || !sv->str || sv->length == 0)
    return;

  while (sv->length > 0 && isspace((unsigned char)*sv->str)) {
    sv->str++;
    sv->length--;
  }
}

void str_view_trim_end(str_view *sv)
{
  if (!sv || !sv->str || sv->length == 0)
    return;

  while (sv->length > 0 && isspace((unsigned char)sv->str[sv->length - 1]))
    sv->length--;
}

void str_view_trim(str_view *sv)
{
  str_view_trim_start(sv);
  str_view_trim_end(sv);
}

void str_view_chop_left(str_view *sv, size_t n)
{
  if (!sv || !sv->str || sv->length == 0 || n == 0)
    return;

  n = n > sv->length ? sv->length : n;

  sv->length -= n;
  sv->str += n;
}

void str_view_chop_right(str_view *sv, size_t n)
{
  if (!sv || !sv->str || sv->length == 0 || n == 0)
    return;

  n = n > sv->length ? sv->length : n;

  sv->length -= n;
}

#endif // STR_VIEW_IMPLEMENTATION
