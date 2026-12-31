# SimpleCompiler

A lightweight compiler front-end implemented in C++ to demonstrate the core principles of compiler design, including lexical analysis and syntactic analysis (parsing). This project is designed as a foundational piece for understanding how high-level code is transformed into structured data (Abstract Syntax Tree).

## Features

- **Lexical Analysis (Lexer):** Tokenizes source code into a stream of tokens, handling identifiers, keywords, operators, and literals.
- **Syntactic Analysis (Parser):** Implements a recursive descent parser to build an Abstract Syntax Tree (AST) from the token stream.
- **Language Subset:** Supports a C-like syntax including:
  - Variable declarations (`int x = 10;`)
  - Assignments (`x = 20;`)
  - Basic arithmetic (`+`, `-`, `*`, `/`), including unary negation
  - Comparisons (`<`, `<=`, `>`, `>=`, `==`, `!=`), with arithmetic precedence
  - Control flow (`if` statements)
  - Output statements (`print`)

## Project Structure

```
compiler-project/
├── src/
│   ├── main.cpp          # Entry point and test driver
│   ├── lexer/
│   │   └── lexer.cpp     # Lexer implementation
│   └── parser/
│       └── parser.cpp    # Parser implementation
├── include/
│   ├── lexer.h           # Lexer and Token definitions
│   └── parser.h          # Parser and AST definitions
├── CMakeLists.txt        # Build configuration
└── README.md             # Project documentation
```

## Getting Started

### Prerequisites

- C++17 compatible compiler (e.g., GCC 9+, Clang 10+)
- CMake 3.10 or higher

### Building the Project

1. Clone the repository:
   ```bash
   git clone <repository-url>
   cd compiler-project
   ```

2. Create a build directory and compile:
   ```bash
   mkdir build
   cd build
   cmake ..
   make
   ```

3. Run the compiler:
   ```bash
   ./compiler
   ```

### Running Tests

Build and run the parser regression tests with CTest:
```bash
cmake -S . -B build -DBUILD_TESTING=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

## Example Usage

The current test driver in `src/main.cpp` processes the following code:
```c
int x = 10;
if (x) {
    print x + 5;
}
```

It outputs the generated tokens and the resulting Abstract Syntax Tree (AST) structure.

## Why This Project?

This project demonstrates several key skills relevant to compiler engineering:
- **String Processing:** Efficiently scanning and categorizing source text.
- **Data Structures:** Designing and manipulating tree-based representations of code.
- **C++ Proficiency:** Using modern C++ features (smart pointers, enums, STL) for systems-level programming.
- **Toolchain Familiarity:** Using CMake for project management and build automation.

## Future Enhancements

- [ ] Semantic Analysis (Type checking, Symbol tables)
- [ ] Intermediate Representation (IR) generation (Three-address code)
- [ ] Support for more complex expressions and control flow (else, loops)
- [ ] Integration with LLVM for backend code generation

## License

This project is licensed under the MIT License.
