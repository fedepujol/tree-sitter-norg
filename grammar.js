/**
 * @file neorg parser
 * @author fedepujol
 * @license MIT
 */

/// <reference types="tree-sitter-cli/dsl" />
// @ts-check
module.exports = grammar({
  name: "norg",
  // externals: ($) => [$.heading_prefix, $._dedent, $._indent],

  rules: {
    source_file: ($) => repeat($._definition),
    _definition: ($) => choice($.heading_definition),

    heading_definition: ($) =>
      seq(
        repeat1($._heading_prefix),
        $._whitespace,
        $._word,
        $.end_definition,
        // repeat(choice($.heading_definition, $._word)),
        // optional(choice($._dedent, $._indent)),
      ),

    title_definition: ($) =>
      seq($._word, optional($._whitespace), optional($.end_definition)),

    end_definition: ($) =>
      choice(
        $._new_line,
        $._carriage_return,
        seq($._new_line, $._carriage_return),
        $._end_of_file,
      ),

    _heading_prefix: (_) => "*",
    _word: ($) => prec.right(1, repeat1($._character)),

    // All whitespace except newline and tabs
    _whitespace: (_) => "/\p{Zs}+/u",

    // Any unicode letter or number
    // flag u => unicode mode. Default mode in Rust-regex
    _character: (_) => token(/[\p{L}\p{N}]/u),

    _new_line: (_) => "\n",
    _carriage_return: (_) => "\r",
    _end_of_file: (_) => "\0",
  },
});
