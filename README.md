# Educational C Compiler for Windows x64 
***(This is an ongoing Project - Features will be added gradually)***

# Roadmap:
[/] Lexer : Fix utf8 handling errors  
[/] Parser : Dynamic extending vector improvements & index based symbol access  
[/] ExpressionEval(x64) : Implement stack based state machine  
[/] linkpe & sections : Align Windows PE structures correctly and Import Address Table & Export Address Table  

# Purpose
C compiler project designed to help programmers understand:
* how compilers work internally
* low-level programming concepts
* type systems and expression parsing
* linking and executable generation
* Windows `PE (.exe / .dll)` structure
* calling conventions and ABI behavior
* Windows `x64` PE generation
* minimal custom linker (dynamic linking only)
* .exe and .dll output support
  
This project is built `for learning and research purposes`

# Historical Context of C

C evolved from earlier typeless languages such as `BCPL` and `B`.
The B language treated variables as machine words without explicit types, which limited safety and expressiveness.

C introduced:
* rich set of operators
* machine independent system programming
* explicit data types
* structured data (`struct`)
* file inclusion 
* pointers comes from B but with type and aritmethic support

These innovations made C both close to hardware and expressive enough for large systems.


