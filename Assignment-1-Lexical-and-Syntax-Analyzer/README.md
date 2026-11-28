# Assignment 1: Lexical Analyzer & Syntax Analyzer

> **Course:** CSE 420 — Compiler Design (BRAC University)  
> **Experiment:** 1 — Constructing a Lexical Analyzer & Syntax Analyzer  
> **Reference Docs:** [Lab 1 Specification](docs/Lab1_spec_Lexical_Analyzer_Syntax_Analyzer.pdf) | [Grammar Specification](docs/Lab1_C_Syntax_Analyzer_Grammar.pdf)

---

## 1. Problem Statement & Objective

The goal of this assignment is to build a **Lexical Analyzer (Scanner)** and a **Syntax Analyzer (Parser)** for a subset of the **C programming language** using **Flex (Lex)** and **Bison (Yacc)**.

- **Lexical Analysis** scans the raw character stream of a C source file, recognizes keywords, identifiers, integer/floating-point constants, operators, and punctuators, tracks line numbers, and emits `<TOKEN>` entries to a log file while passing `symbol_info*` attributes to the parser.
- **Syntax Analysis** parses the token stream according to a specified Context-Free Grammar (CFG) supporting multiple functions, global/local variable declarations, arrays, expressions, and control-flow statements (`if`/`else`, `for`, `while`, `return`, `printf`), logging every matched grammar rule and the corresponding reconstructed source segment.

### Language Subset Characteristics
- Multiple functions are supported (unique function names).
- No preprocessor directives (`#include`, `#define`).
- Variables can be declared in both global scope and inside functions/blocks.
- Standard operator precedence and associativity (consecutive relational/logical operators like `a < b < c` or `a && b && c` are excluded).
- `break` and `switch-case` statements are not used in the grammar subset.

---

## 2. Lexical Specification

### 2.1 Keywords
| Keyword | Token | Keyword | Token | Keyword | Token |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `if` | `IF` | `else` | `ELSE` | `void` | `VOID` |
| `for` | `FOR` | `while` | `WHILE` | `switch` | `SWITCH` |
| `do` | `DO` | `break` | `BREAK` | `default` | `DEFAULT` |
| `int` | `INT` | `char` | `CHAR` | `goto` | `GOTO` |
| `float` | `FLOAT` | `double` | `DOUBLE` | `return` | `RETURN` |
| `continue` | `CONTINUE` | `case` | `CASE` | `printf` | `PRINTLN` |

### 2.2 Constants & Identifiers
- **`CONST_INT`**: One or more consecutive digits (`[0-9]+`). Sign (`+`/`-`) is handled as a unary operator, not part of the literal.
- **`CONST_FLOAT`**: Floating-point literals supporting decimal and scientific notation (e.g., `3.14159`, `3.14159E-10`, `.314159`, `314159E10`).
- **`ID`**: Starts with `[A-Za-z_]` followed by `[A-Za-z0-9_]*`.

### 2.3 Operators & Punctuators
| Symbols | Token | Symbols | Token |
| :--- | :--- | :--- | :--- |
| `+`, `-` | `ADDOP` | `(` , `)` | `LPAREN`, `RPAREN` |
| `*`, `/`, `%` | `MULOP` | `{` , `}` | `LCURL`, `RCURL` |
| `++`, `--` | `INCOP`, `DECOP` | `[` , `]` | `LTHIRD`, `RTHIRD` |
| `<`, `>`, `==`, `<=`, `>=`, `!=` | `RELOP` | `,` | `COMMA` |
| `=` | `ASSIGNOP` | `:` | `COLON` |
| `&&`, `\|\|` | `LOGICOP` | `;` | `SEMICOLON` |
| `!` | `NOT` | | |

---

## 3. Context-Free Grammar (CFG)

The parser in [src/22201562.y](src/22201562.y) implements the full grammar from [Lab1_C_Syntax_Analyzer_Grammar.pdf](docs/Lab1_C_Syntax_Analyzer_Grammar.pdf):

```yacc
start : program ;

program : program unit | unit ;

unit : variable_decl | func_definition ;

func_definition : type_specifier ID LPAREN param_list RPAREN compound_statement
                | type_specifier ID LPAREN RPAREN compound_statement ;

param_list : param_list COMMA type_specifier ID
           | param_list COMMA type_specifier
           | type_specifier ID
           | type_specifier ;

compound_statement : LCURL statements RCURL
                   | LCURL RCURL ;

variable_decl : type_specifier declaration_list SEMICOLON ;

type_specifier : INT | FLOAT | VOID | CHAR ;

declaration_list : declaration_list COMMA ID
                 | declaration_list COMMA ID LTHIRD CONST_INT RTHIRD
                 | ID
                 | ID LTHIRD CONST_INT RTHIRD ;

statements : statement | statements statement ;

statement : variable_decl
          | expression_statement
          | compound_statement
          | FOR LPAREN expression_statement expression_statement expression RPAREN statement
          | IF LPAREN expression RPAREN statement
          | IF LPAREN expression RPAREN statement ELSE statement
          | WHILE LPAREN expression RPAREN statement
          | PRINTLN LPAREN ID RPAREN SEMICOLON
          | RETURN expression SEMICOLON ;

expression_statement : SEMICOLON | expression SEMICOLON ;

variable : ID | ID LTHIRD expression RTHIRD ;

expression : logic_expression | variable ASSIGNOP logic_expression ;

logic_expression : rel_expression | rel_expression LOGICOP rel_expression ;

rel_expression : simple_expression | simple_expression RELOP simple_expression ;

simple_expression : term | simple_expression ADDOP term ;

term : unary_expression | term MULOP unary_expression ;

unary_expression : ADDOP unary_expression | NOT unary_expression | factor_info ;

factor_info : factor ;

factor : variable
       | ID LPAREN argument_list RPAREN
       | LPAREN expression RPAREN
       | CONST_INT
       | CONST_FLOAT
       | variable INCOP
       | variable DECOP ;

argument_list : arguments | /* empty */ ;

arguments : arguments COMMA logic_expression | logic_expression ;
```

---

## 4. Implementation Details

- **Scanner-Parser Communication (`YYSTYPE`)**: Both [src/22201562.l](src/22201562.l) and [src/22201562.y](src/22201562.y) define `#define YYSTYPE symbol_info*`. Whenever the lexer matches an identifier, constant, or operator, it instantiates a `symbol_info(yytext, "<TOKEN_TYPE>")` object and assigns it to `yylval`. Punctuators and keywords that carry no extra lexeme data simply return their token ID.
- **Ambiguity & Conflict Resolution**: The classic **dangling-else** shift/reduce ambiguity between `IF (...) statement` and `IF (...) statement ELSE statement` is resolved cleanly using Bison precedence declarations:
  ```yacc
  %nonassoc LOWER_THAN_ELSE
  %nonassoc ELSE
  ```
  with `%prec LOWER_THAN_ELSE` on the `IF` rule without `ELSE`, resulting in **0 shift/reduce and 0 reduce/reduce conflicts**.
- **Parse Tree / Code Reconstruction**: Each grammar reduction rule formats and propagates the matched source text upward via `$$ = new symbol_info(..., "<non-terminal>")` and writes both the rule name and the matched code snippet to the output log (`22201562_log.txt`), ending with `Total lines: <line_num>`.

---

## 5. Build & Run

### Using the provided script
```bash
cd src
bash script.sh
```

### Manual build & custom input
```bash
cd src
yacc -d -y --debug --verbose 22201562.y
g++ -w -c -o y.o y.tab.c
flex 22201562.l
g++ -fpermissive -w -c -o l.o lex.yy.c
g++ y.o l.o -o parser
./parser ../samples/input.txt
```

Sample inputs (`input.txt`, `input1.txt`, `input2.txt`) and their corresponding logs (`expected_log.txt`, `my_log(1).txt`, `my_log(2).txt`) are available in [samples/](samples/).
