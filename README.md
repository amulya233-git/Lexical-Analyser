Lexical Analyzer

📌 Description

The Lexical Analyzer is a console-based application developed in C that performs lexical analysis on C source code. It reads a source file and breaks it into meaningful tokens such as keywords, identifiers, constants, operators, and symbols while detecting lexical errors.

This project demonstrates the fundamentals of compiler design, string processing, and file handling in C.

⚙️ Features

Identifies C keywords, identifiers, operators, and symbols

Detects numeric, character, and string constants

Skips comments and preprocessor directives

Validates brackets and reports lexical errors

Handles integer, float, binary, octal, and hexadecimal constants

🛠 Technologies Used

Language: C Programming

Concepts Covered: Lexical Analysis, File Handling, Strings, Pointers

Compiler/IDE: GCC / Code::Blocks / DevC++

📂 Project Structure

LexicalAnalyzer/
├── main.c # Reads source file and invokes lexer
├── lexer.c # Tokenization and lexical rules
├── lexer.h # Function declarations
└── README.md # Project documentation

▶️ Usage

Compile the program:

gcc main.c lexer.c -o lexer


Run the program:

./lexer sample.c


The analyzer displays tokens and reports any lexical errors found in the source file.

📚 Learning Outcomes

Understanding lexical analysis in compiler design

Token classification and pattern recognition

File handling and dynamic memory allocation

Error detection and validation logic

🚧 Limitations

Supports only basic C syntax

No syntax or semantic analysis

Console-based output only

👨‍💻 Author

Amulya M

📜 License

Open-source and intended for educational purposes
