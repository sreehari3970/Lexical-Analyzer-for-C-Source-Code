# Lexical-Analyzer-for-C-Source-Code
# 🔍 Lexical Analyzer in C

![Language](https://img.shields.io/badge/language-C-blue) ![Platform](https://img.shields.io/badge/platform-Linux-lightgrey)

A command-line tool that reads a C source file character by character, classifies its tokens, prints them in color and reports common lexical and bracket errors.

## ✨ Features

- Identifies keywords, identifiers, constants, operators and delimiters
- Supports decimal, binary, octal and hexadecimal integers
- Detects invalid identifiers and number literals
- Detects unmatched or unclosed `()`, `{}` and `[]`
- Color-coded output using ANSI escape codes

## 📁 Project Structure

| File | Description |
|---|---|
| `main_2.c` | Entry point, file scanning and bracket tracking |
| `lexer.h` | Token types, color macros and function prototypes |
| `identify_type.c` | Token classification |
| `error_validation.c` | Number literal checks |
| `test_input.c` | Sample input file |

## 🛠️ Build

```bash
gcc main_2.c identify_type.c error_validation.c -o lexer
```

## 🚀 Usage

```bash
./lexer test_input.c
```

The input file must have a `.c` extension.

## ⚙️ How It Works

Letters, digits and underscores are collected into a buffer. When another character is reached, the buffered word is classified and that character is processed on its own.

| Token | Examples |
|---|---|
| Keywords | `int`, `static`, `while`, `return` |
| Identifiers | `count`, `main` |
| Constants | `25`, `0b101`, `017`, `0x1F` |
| Operators | `+` `-` `*` `/` `=` `<` `>` `&` |
| Delimiters | `;` `()` `{}` `[]` |

| Error | Example |
|---|---|
| Identifier starting with a digit | `1abc` |
| Invalid binary digit | `0b102` |
| Invalid octal digit | `089` |
| Invalid hexadecimal digit | `0x1G` |
| Unbalanced brackets | a missing `}` |

## 🔭 Scope and Future Work

- String literals and comments are not treated as single tokens
- Multi-character operators such as `==` and `++` are read as two operators
