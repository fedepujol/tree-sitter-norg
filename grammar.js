/**
 * @file neorg parser
 * @author fedepujol
 * @license MIT
 */

/// <reference types="tree-sitter-cli/dsl" />
// @ts-check
module.exports = grammar({
  name: "norg",

  externals: ($) => [$.heading_marker, $.end_marker],

  rules: {
    document: ($) => repeat($._definition),
    _definition: ($) => choice($.heading_definition),

    heading_definition: ($) =>
      seq(
        $.heading_marker,
        $._whitespace,
        $._text,
        optional($._whitespace),
        $._newline_or_eof,
        repeat(choice($.heading_definition, $._text)),
      ),

    // All whitespace except newline and tabs
    _whitespace: (_) => "/\p{Zs}+/u",
    _newline_or_eof: (_) => choice("\n", "\r", "\r\n", "\0"),
    _text: (_) => "/[^\n]/",
  },
});
