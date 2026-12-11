#pragma once

#include <stdint.h>

typedef struct {
  const char *const *words;
  uint16_t count;
} WordList;

extern const WordList WORDS_RU;
extern const WordList WORDS_EN;
