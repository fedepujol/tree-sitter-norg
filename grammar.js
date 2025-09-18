/**
 * @file neorg parser
 * @author fedepujol
 * @license MIT
 */

/// <reference types="tree-sitter-cli/dsl" />
// @ts-check
module.exports = grammar({
  name: "norg",

  externals: ($) => [$.heading_marker],

  rules: {
    document: ($) => repeat($._definition),
    _definition: ($) => choice($.heading_definition),

    heading_definition: ($) =>
      seq(
        $.heading_marker,
        $._whitespace,
        // $._title,
        // optional($._whitespace),
        optional($._newline_or_eof),
      ),

    // _paragraph: ($) =>
    //   seq(
    //     repeat1(
    //       seq($._word, optional($._whitespace), optional($._newline_or_eof)),
    //     ),
    //     $._newline_or_eof,
    //   ),

    // _title: ($) => repeat1($._word),
    // _word: ($) =>
    //   prec.right(seq(repeat1($._character), optional($._whitespace))),

    // _character: (_) => "/[\p{L}\p{N}]/u",

    // All whitespace except newline and tabs
    _whitespace: (_) => "/\p{Zs}+/u",
    _newline_or_eof: (_) => choice("\n", "\r", "\r\n", "\0"),
  },
});
