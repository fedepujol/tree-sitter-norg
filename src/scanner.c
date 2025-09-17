#include "tree_sitter/alloc.h"
#include "tree_sitter/array.h"
#include "tree_sitter/parser.h"
#include <stddef.h>
#include <stdint.h>
#include <stdlib.h>
#include <wctype.h>

typedef enum {
  HEADING_MARKER
} TokeyType;

typedef enum {
  HEADING
} BlockType;

typedef struct {
    BlockType type;
    uint8_t level;
} Block;

typedef struct {
    Array(Block *) * open_blocks;
} Scanner;

// PROTOTYPES
bool is_whitespace(int32_t character);
void *tree_sitter_norg_external_scanner_create();
bool tree_sitter_norg_external_scanner_scan(void *payload, TSLexer *lexer, const bool *valid_symbols);
void tree_sitter_norg_external_scanner_destroy(void *payload);
unsigned tree_sitter_norg_external_scanner_serialize(void *payload, char *buffer);
void tree_sitter_norg_external_scanner_deserialize(void *payload, const char *buffer, unsigned length);

// HELPERS
void push_blocks(Scanner *scanner, BlockType type, uint8_t level) {
  Block *block = ts_malloc(sizeof(Block));
  block->type = type;
  block->level = level;

  array_push(scanner->open_blocks, block);
}

static inline void advance(TSLexer *lexer) {
  lexer->advance(lexer, false);
}

static inline void skip(TSLexer *lexer) {
  lexer->advance(lexer, true);
}

bool is_whitespace(int32_t character) {
  return iswspace(character) && character != '\n' && character != '\r';
}

uint8_t consume_chars(TSLexer *lexer, char c) {
  uint8_t count = 0;

  while (lexer->lookahead == c) {
    lexer->advance(lexer, false);
    count++;
  }

  return count;
}

bool parse_close_heading(TSLexer *lexer) {
  lexer->mark_end(lexer);

  uint8_t consumed = consume_chars(lexer, '*');
  return false;
}

// TREE-SITTER
void *tree_sitter_norg_external_scanner_create() {
  Scanner *scanner = (Scanner *) ts_malloc(sizeof(Scanner));

  scanner->open_blocks = ts_malloc(sizeof(Array(Block *)));
  array_init(scanner->open_blocks);
  return scanner;
}

bool tree_sitter_norg_external_scanner_scan(void *payload, TSLexer *lexer, const bool *valid_symbols) {

  if (lexer->eof(lexer)) {
    return false;
  }

  if (valid_symbols[HEADING_MARKER] && parse_close_heading(lexer)) {
    lexer->result_symbol = HEADING_MARKER;
    return true;
  }

  return false;
}

void tree_sitter_norg_external_scanner_destroy(void *payload) {
  Scanner *scanner = (Scanner *) payload;

  for (size_t i = 0; i < scanner->open_blocks->size; i++) {
    ts_free(array_get(scanner->open_blocks, i));
  }

  array_delete(scanner->open_blocks);
  ts_free(scanner);
}

unsigned tree_sitter_norg_external_scanner_serialize(void *payload, char *buffer) {
  return 0;
}

void tree_sitter_norg_external_scanner_deserialize(void *payload, const char *buffer, unsigned length) {}
