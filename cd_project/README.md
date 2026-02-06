# Data Cleaning DSL Compiler

A powerful compiler for **CleanLang**, a domain-specific language (DSL) designed to simplify data cleaning operations. This compiler transforms human-readable data cleaning scripts into executable Python code using Pandas and NumPy.

## Overview

CleanLang provides an intuitive syntax for common data cleaning tasks like handling missing values, type conversion, filtering, deduplication, and data transformation. Instead of writing complex Python scripts, users can write concise CleanLang programs and the compiler generates optimized Python code.

## Features

- **Intuitive DSL Syntax**: Write data cleaning operations in a natural, easy-to-read language
- **Semantic Analysis**: Symbol table management and semantic validation
- **Python Code Generation**: Compiles to efficient Python code using Pandas and NumPy
- **Error Handling**: Comprehensive compile-time error checking and runtime error handling
- **Data Operations Supported**:
  - Load CSV files
  - Handle missing values (FILLNA, DROPNA)
  - Type conversion (CHANGE_TYPE)
  - String operations (TRIM, TO_LOWERCASE, TO_UPPERCASE)
  - Data filtering and sorting
  - Column selection and renaming
  - Deduplication
  - Data summary and output

## Prerequisites

- **GCC** - C compiler
- **Flex** - Lexical analyzer generator
- **Bison** - Parser generator
- **Python 3** - For running generated code
- **Pandas & NumPy** - Python libraries for the generated code

### Installation on Windows

```bash
# Using Chocolatey
choco install gcc
choco install winflexbison
```

### Installation on Linux/macOS

```bash
# Ubuntu/Debian
sudo apt-get install gcc flex bison python3 python3-pip
pip3 install pandas numpy

# macOS
brew install gcc flex bison python3
pip3 install pandas numpy
```

## Building the Compiler

```bash
make clean
make
```

This will generate the `compiler` executable.

## Project Structure

```
cd_project/
├── Makefile              # Build configuration
├── compiler.c            # Main driver, semantic analyzer, code generator
├── codegen.h             # Code generation function declarations
├── parser.y              # Parser grammar (Yacc/Bison definition)
├── lexer.l               # Lexer definition (Flex specification)
├── symbol_table.c        # Symbol table implementation
├── symbol_table.h        # Symbol table header
├── parser.tab.c          # Generated parser (from Bison)
├── parser.tab.h          # Generated parser header
├── cleaning.dsl          # Example CleanLang script
├── input.csv             # Example input data
└── README.md             # This file
```

## Usage

### Basic Syntax

```
compiler <input.dsl> -o <output.py>
```

### Example

Given a CleanLang script (`cleaning.dsl`):

```
LOAD "input.csv";
PRINT HEAD 3;
FILLNA "Price" WITH MEAN;
FILLNA "Comments" WITH "No Comment";
DROPNA IN "ProductName";
CHANGE_TYPE "Stock" TO "integer";
CHANGE_TYPE "Price" TO "float";
REPLACE "extra stock" WITH "Surplus" IN "Comments";
RENAME "Comments" TO "Notes";
TRIM "ProductName";
TO_LOWERCASE "Category";
FILTER "Stock" > 0;
DROP "ProductID";
DEDUPLICATE ON "ProductName", "Category";
SELECT "ProductName", "Category", "Price", "Stock", "Notes";
SORT BY "Price" DESC;
SHOW SUMMARY;
SAVE "cleaned_data.csv";
PRINT HEAD 10;
```

Compile it:

```bash
./compiler cleaning.dsl -o cleaned_output.py
```

Run the generated Python code:

```bash
python3 cleaned_output.py
```

## CleanLang Commands

| Command | Description | Example |
|---------|-------------|---------|
| `LOAD "file"` | Load a CSV file | `LOAD "input.csv";` |
| `SAVE "file"` | Save to a CSV file | `SAVE "cleaned_data.csv";` |
| `PRINT HEAD n` | Print first n rows | `PRINT HEAD 5;` |
| `SHOW SUMMARY` | Display data summary | `SHOW SUMMARY;` |
| `FILLNA col WITH expr` | Fill missing values | `FILLNA "Price" WITH MEAN;` |
| `DROPNA IN col` | Drop rows with missing values in column | `DROPNA IN "ProductName";` |
| `CHANGE_TYPE col TO type` | Convert column type | `CHANGE_TYPE "Stock" TO "integer";` |
| `REPLACE old WITH new IN col` | Replace values in column | `REPLACE "old_val" WITH "new_val" IN "col";` |
| `RENAME col TO newname` | Rename a column | `RENAME "Comments" TO "Notes";` |
| `TRIM col` | Remove whitespace | `TRIM "ProductName";` |
| `TO_LOWERCASE col` | Convert to lowercase | `TO_LOWERCASE "Category";` |
| `TO_UPPERCASE col` | Convert to uppercase | `TO_UPPERCASE "Category";` |
| `FILTER col op value` | Filter rows | `FILTER "Stock" > 0;` |
| `SORT BY col order` | Sort data | `SORT BY "Price" DESC;` |
| `SELECT cols` | Select specific columns | `SELECT "Name", "Price", "Stock";` |
| `DEDUPLICATE ON cols` | Remove duplicates | `DEDUPLICATE ON "ProductName", "Category";` |
| `DROP col` | Remove a column | `DROP "ProductID";` |

## Example Workflow

1. **Prepare your data** (`input.csv`)
2. **Write a CleanLang script** (`cleaning.dsl`)
3. **Compile the script**:
   ```bash
   make
   ./compiler cleaning.dsl -o output.py
   ```
4. **Run the generated Python code**:
   ```bash
   python3 output.py
   ```
5. **Check the cleaned output** (`cleaned_data.csv`)

## Implementation Details

### Compiler Architecture

```
Input DSL → Lexer → Tokens → Parser → AST → Semantic Analysis → Code Generator → Python Output
```

- **Lexer** (`lexer.l`): Tokenizes CleanLang syntax using Flex
- **Parser** (`parser.y`): Builds abstract syntax tree using Bison
- **Semantic Analysis** (`compiler.c`): Validates operations and maintains symbol table
- **Code Generator** (`compiler.c`, `codegen.h`): Generates Python/Pandas code

### Symbol Table

The symbol table (`symbol_table.c`) tracks:
- Loaded CSV files and their columns
- Column types and metadata
- Variable assignments

This enables semantic checking and prevents operations on non-existent columns.

## Generated Python Output

The compiler generates Python code with:
- Automatic imports (pandas, numpy)
- Try-except error handling
- Proper exception messages for common errors (FileNotFoundError, KeyError)

## Limitations & Future Work

- Currently supports CSV files only
- Type conversion limited to integer, float, string
- No user-defined functions or variables
- No support for complex conditional logic
- Performance optimization opportunities

## Troubleshooting

### Common Errors

| Error | Solution |
|-------|----------|
| "Column not found" | Ensure column name is correct and matches CSV header |
| "LOAD before operations" | Always start with `LOAD` command |
| "File not found" | Verify CSV file path is correct |
| Build fails | Ensure Flex, Bison, and GCC are installed |

## Contributing

To extend CleanLang:

1. Add new tokens in `lexer.l`
2. Define grammar rules in `parser.y`
3. Implement semantic checks in `compiler.c`
4. Add code generation logic in `codegen.h`

## License

This project is developed for educational purposes.

## Author

Developed as a compiler design project demonstrating lexical analysis, parsing, and code generation using industry-standard tools (Flex, Bison, and C).
