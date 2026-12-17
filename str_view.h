#ifndef STR_VIEW_H
#define STR_VIEW_H

#include <ctype.h>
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
bool str_view_starts_with(str_view sv, const char *prefix);
bool str_view_ends_with(str_view sv, const char *suffix);
void str_view_trim_start(str_view *sv);
void str_view_trim_end(str_view *sv);
void str_view_trim(str_view *sv);
void str_view_chop_left(str_view *sv, size_t n);
void str_view_chop_right(str_view *sv, size_t n);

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

bool str_view_starts_with(str_view sv, const char *prefix)
{
  if (!prefix)
    return false;

  size_t prefix_length = strlen(prefix);

  if (prefix_length > sv.length)
    return false;

  if (prefix_length == 0)
    return true;

  if (!sv.str)
    return false;

  return memcmp(sv.str, prefix, prefix_length) == 0;
}

bool str_view_ends_with(str_view sv, const char *suffix)
{
  if (!suffix)
    return false;

  size_t suffix_length = strlen(suffix);

  if (suffix_length > sv.length)
    return false;

  if (suffix_length == 0)
    return true;

  if (!sv.str)
    return false;

  return memcmp(sv.str + (sv.length - suffix_length), suffix, suffix_length) ==
         0;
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
