#include "tree_sitter/parser.h"
#include <stddef.h>
#include <stdint.h>
#include <wctype.h>

typedef enum {
  HEADING_MARKER
} TokeyType;

bool is_whitespace(int32_t character) {
  return iswspace(character) && character != '\n' && character != '\r';
}

// TREE-SITTER
void *tree_sitter_norg_external_scanner_create() {
  // Scanner *scanner = (Scanner *) ts_malloc(sizeof(Scanner));

  // scanner->open_blocks = ts_malloc(sizeof(Array(Block *)));
  // array_init(scanner->open_blocks);
  // return scanner;
  return NULL;
}

bool tree_sitter_norg_external_scanner_scan(void *payload, TSLexer *lexer, const bool *valid_symbols) {
  if (lexer->eof(lexer)) {
    return true;
  }

  if (valid_symbols[HEADING_MARKER] && lexer->lookahead == '*') {
    // lexer->mark_end(lexer);

    // uint8_t count = 0;
    // while (lexer->lookahead == '*') {
    //   lexer->advance(lexer, false);
    //   ++count;
    // }

    // if (!is_whitespace(lexer->lookahead)) {
    //   return false;
    // }

    // if (count > 0) {
    //   lexer->mark_end(lexer);
    //   lexer->result_symbol = HEADING_MARKER;
    return true;
    // }
  }

  return false;
}

void tree_sitter_norg_external_scanner_destroy(void *payload) {
  // Scanner *scanner = (Scanner *) payload;

  // for (size_t i = 0; i < scanner->open_blocks->size; i++) {
  //   ts_free(array_get(scanner->open_blocks, i));
  // }

  // array_delete(scanner->open_blocks);
  // ts_free(scanner);
}

unsigned tree_sitter_norg_external_scanner_serialize(void *payload, char *buffer) {
  // Scanner *scanner = (Scanner *) payload;
  // unsigned size = 0;

  // for (size_t i = 0; i < scanner->open_blocks->size; i++) {
  //   Block *block = *array_get(scanner->open_blocks, i);
  //   buffer[size++] = (char) block->type;
  //   buffer[size++] = (char) block->level;
  // }

  // return size;
  return 0;
}

void tree_sitter_norg_external_scanner_deserialize(void *payload, const char *buffer, unsigned length) {
  // Scanner *scanner = (Scanner *) payload;
  // array_init(scanner->open_blocks);
  // size_t size = 0;

  // while (size < length) {
  //   BlockType blockType = (BlockType) buffer[size++];
  //   uint8_t level = (uint8_t) buffer[size++];
  //   push_blocks(scanner, blockType, level);
  // }
}
