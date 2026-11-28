# CSE 420: Compiler Design — C-Subset Compiler Front-End

A modular compiler front-end for a subset of the C programming language, built with **Flex (Lex)**, **Bison (Yacc)**, and **C++** as part of **CSE 420: Compiler Design** at **BRAC University**.

This repository documents the incremental construction of a compiler front-end from raw source characters to a scoped symbol table:

1. **Assignment 1 — Lexical & Syntax Analyzer**: Scans C source code into tokens using regular expressions (Flex) and parses them against a Context-Free Grammar (Bison/Yacc) with zero shift/reduce conflicts.
2. **Assignment 2 — Scoped Symbol Table Generation**: Integrates a hierarchical stack of chained hash tables (`SymbolTable` & `ScopeTable`) into the parser to track variables, arrays, and function signatures across nested lexical scopes.

---

## Architecture Overview

```
C Source Code (.c / .txt)
        │
        ▼
┌──────────────────────────────┐
│  Lexical Analyzer (Flex)     │  Regex rules -> Tokens + symbol_info* (yylval)
│  *.l                         │  Tracks line numbers, keywords, literals, IDs, ops
└──────────────┬───────────────┘
               │ Token stream
               ▼
┌──────────────────────────────┐
│  Syntax Analyzer (Bison)     │  LALR(1) CFG parsing & reduction logging
│  *.y                         │  Dangling-else resolution (%nonassoc)
└──────────────┬───────────────┘
               │ Grammar-directed semantic actions (Assignment 2)
               ▼
┌──────────────────────────────┐
│  Scoped Symbol Table (C++)   │  Stack of ScopeTables (chained hash tables)
│  symbol_table.h              │  Enter/exit scopes, variable/array/function
│  scope_table.h               │  metadata, upward scope lookup, arg checking
│  symbol_info.h               │
└──────────────────────────────┘
```

---

## Repository Structure

```
CSE-420/
├── Assignment-1-Lexical-and-Syntax-Analyzer/
│   ├── README.md          # Full Lab 1 spec, token tables, CFG grammar & design notes
│   ├── docs/              # Original lab specification & grammar PDFs
│   ├── src/               # Flex (.l), Bison (.y), symbol_info.h, script.sh
│   └── samples/           # Test inputs and expected parse/token logs
│
└── Assignment-2-Symbol-Table-Generation/
    ├── README.md          # Full Lab 2 spec, scoped hash-table design & semantic actions
    ├── docs/              # Original lab specification PDF & change description
    ├── src/               # Flex (.l), Bison (.y), symbol_info.h, scope_table.h, symbol_table.h, script.sh
    └── samples/           # Test C programs and expected symbol-table logs
```

---

## Tech Stack

- **Scanner Generator**: Flex (Lex)
- **Parser Generator**: Bison (Yacc)
- **Implementation Language**: C++
- **Build & Automation**: `g++`, Bash (`script.sh`)

---

## Quick Start

Each assignment folder contains a `src/script.sh` script that compiles the Bison parser, Flex scanner, and C++ sources, then runs the resulting binary on a sample input file.

```bash
# Example: Assignment 1
cd Assignment-1-Lexical-and-Syntax-Analyzer/src
yacc -d -y --debug --verbose 22201562.y
g++ -w -c -o y.o y.tab.c
flex 22201562.l
g++ -fpermissive -w -c -o l.o lex.yy.c
g++ y.o l.o -o parser
./parser ../samples/input.txt
```

See each assignment's `README.md` for full problem specifications, grammar rules, design decisions, and sample outputs.
