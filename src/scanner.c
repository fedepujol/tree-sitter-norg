#include "tree_sitter/array.h"
#include "tree_sitter/parser.h"
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <wctype.h>

enum TokenType {
  HEADING,
  QUOTE,
  ORDERED_LIST,
  UNORDERED_LIST,
  WHITESPACE,
  INDENT,
  DEDENT,
  WEAK_MODIFIERS
};

typedef struct {
  Array(uint16_t) indents;
} Scanner;

// PROTOTYPES
bool is_whitespace(int32_t character);

void *tree_sitter_norg_external_scanner_create();
bool tree_sitter_norg_external_scanner_scan(void *payload, TSLexer *lexer,
                                            const bool *valid_symbols);
void tree_sitter_norg_external_scanner_destroy(void *payload);
unsigned tree_sitter_norg_external_scanner_serialize(void *payload,
                                                     char *buffer);
void tree_sitter_norg_external_scanner_deserialize(void *payload,
                                                   const char *buffer,
                                                   unsigned length);

// MAIN
static inline void advance(TSLexer *lexer) { lexer->advance(lexer, false); }

static inline void skip(TSLexer *lexer) { lexer->advance(lexer, true); }

bool is_whitespace(int32_t character) {
  return iswspace(character) && character != '\n' && character != '\r';
}

void *tree_sitter_norg_external_scanner_create() {
  Scanner *scanner = calloc(1, sizeof(Scanner));
  array_init(&scanner->indents);
  tree_sitter_norg_external_scanner_deserialize(scanner, NULL, 0);
  return scanner;
}

bool tree_sitter_norg_external_scanner_scan(void *payload, TSLexer *lexer,
                                            const bool *valid_symbols) {

  Scanner *scanner = (Scanner *)payload;

  if (lexer->eof(lexer)) {
    return false;
  }

  if (lexer->get_column(lexer) == 0 && is_whitespace(lexer->lookahead)) {
    while (is_whitespace(lexer->lookahead)) {
      advance(lexer);
    }

    lexer->result_symbol = WHITESPACE;
    return true;
  }

  // PARSE HEADING
  if (valid_symbols[HEADING] && lexer->lookahead == '*') {
    int32_t character = lexer->lookahead;

    size_t count = 0;

    lexer->mark_end(lexer);

    while (lexer->lookahead == character) {
      count++;
      advance(lexer);
    }

    if (!is_whitespace(lexer->lookahead)) {
      if (count >= 2 &&
          (lexer->lookahead == '\n' || lexer->lookahead == '\r')) {
        advance(lexer);

        lexer->mark_end(lexer);
        return true;
      }

      switch (character) {
      case '*':
        lexer->result_symbol = HEADING;
        return true;
      default:
        return false;
      }

      return false;
    }
  }

  return false;
}

void tree_sitter_norg_external_scanner_destroy(void *payload) {
  Scanner *scanner = (Scanner *)payload;
  array_delete(&scanner->indents);
  free(scanner);
}

unsigned tree_sitter_norg_external_scanner_serialize(void *payload,
                                                     char *buffer) {
  Scanner *scanner = (Scanner *)payload;

  return 0;
}

void tree_sitter_norg_external_scanner_deserialize(void *payload,
                                                   const char *buffer,
                                                   unsigned length) {
  Scanner *scanner = (Scanner *)payload;
  array_delete(&scanner->indents);
}
