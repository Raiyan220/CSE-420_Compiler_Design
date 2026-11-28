# Assignment 2: Symbol Table Generation

> **Course:** CSE 420 — Compiler Design (BRAC University)  
> **Experiment:** 2 — Symbol Table Generation  
> **Reference Docs:** [Lab 2 Specification](docs/Lab2_spec_Symbol_Table_Generation.pdf) | [Change Description](docs/change_description.txt)

---

## 1. Problem Statement & Objective

Building on Assignment 1's lexical and syntax analyzer, this assignment implements a **scoped Symbol Table** to track identifiers—**variables**, **arrays**, and **functions**—across nested lexical scopes (global scope, function bodies, and compound blocks such as `if`/`for`/`while`).

Whenever the parser enters a new block, a new `scope_table` is pushed onto the `symbol_table` stack; declarations insert symbols into the innermost (current) scope; identifier lookups search from the innermost scope outward through `parent_scope` pointers (enabling variable shadowing); and exiting a block prints the active scope stack and pops the current `scope_table`.

---

## 2. Data Structures & Architecture

### 2.1 `symbol_info` ([src/symbol_info.h](src/symbol_info.h))
Extended from Assignment 1 to store rich semantic metadata for three identifier kinds:
1. **Normal Variable**: `symbol_kind = "variable"`, `data_type` (`int`, `float`, `void`, `char`)
2. **Array Variable**: `symbol_kind = "array"`, `data_type`, `array_size`
3. **Function Definition**: `symbol_kind = "function"`, `data_type` (return type), `param_count`, `param_details` (formatted signature string), and `param_types` (`vector<string>` for call-site argument type checking)

### 2.2 `scope_table` ([src/scope_table.h](src/scope_table.h))
Implements a **chained hash table** (`vector<list<symbol_info*>>`) representing a single lexical scope:
- **Hash Function**: Modular ASCII sum:
  $$\text{hash}(\text{name}) = \left(\sum_{c \in \text{name}} \text{ASCII}(c)\right) \bmod \text{bucket\_count}$$
- **Scope Metadata**: `unique_id` (sequential scope ID) and `parent_scope` pointer.
- **Core Operations**:
  - `insert_in_scope(symbol_info*)`: Rejects duplicates within the same scope; otherwise appends to the bucket list.
  - `lookup_in_scope(symbol_info*)`: Hashes the symbol name and scans the bucket chain.
  - `delete_from_scope(symbol_info*)`: Removes a symbol entry from its bucket list.
  - `print_scope_table(ofstream&)`: Formats non-empty buckets and symbol metadata (`Variable`, `Array`, or `Function Definition`).

### 2.3 `symbol_table` ([src/symbol_table.h](src/symbol_table.h))
Maintains a **linked stack of `scope_table`s** via `current_scope`:
- `enter_scope(outlog)`: Increments `current_scope_id`, pushes a new `scope_table` pointing to the previous `current_scope`, and logs `New ScopeTable with ID <id> created`.
- `exit_scope(outlog)`: Prints all active scopes (`print_all_scopes`), pops and deallocates `current_scope`, and logs `Scopetable with ID <id> removed`.
- `insert(symbol)` / `remove(symbol)`: Delegates to `current_scope`.
- `lookup(symbol)`: Traverses from `current_scope` up through `parent_scope` until found or `NULL`.
- `print_all_scopes(outlog)`: Prints the entire scope stack from innermost to global scope, bounded by `################################`.

---

## 3. Grammar-Directed Semantic Actions ([src/22201562.y](src/22201562.y))

- **Global Scope**: Initialized in `main()` before `yyparse()` with bucket size `10` (`ScopeTable # 1`).
- **Variable & Array Declarations** (`variable_decl`, `declaration_list`): Captures `type_specifier` and inserts each scalar variable or sized array into `current_scope`.
- **Function Definitions** (`func_definition`): Uses a **mid-rule action** between `RPAREN` and `compound_statement` to:
  1. Insert the function symbol (return type, parameter count, parameter details) into the enclosing scope.
  2. Call `enter_scope()` for the function body.
  3. Insert all function parameters into the newly created function scope.
  4. Set an `is_function_body` flag so `compound_statement` does not open a duplicate scope.
- **Nested Blocks** (`compound_statement`): Non-function blocks (`if`, `else`, `for`, `while`, standalone `{ ... }`) enter a new scope at `LCURL` and exit it at `RCURL`.
- **Function Call Checking** (`factor : ID LPAREN argument_list RPAREN`): Looks up the called function in `symbol_table` and checks argument types against `param_types`.

---

## 4. Build & Run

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
g++ y.o l.o -o compiler
./compiler ../samples/input.c
```

Sample C programs (`input.c`, `input1.c`, `input2.c`, `input3.c`) and their expected symbol-table logs (`expected_log.txt`, `log1.txt`, `log2.txt`, `log3.txt`) are in [samples/](samples/).
