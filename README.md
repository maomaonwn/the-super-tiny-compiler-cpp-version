### 简介

本项目学习于[super tiny compiler](https://github.com/jamiebuilds/the-super-tiny-compiler)（CC BY 4.0），在之上进行了部分修改，主要是适配C++语言。

---

### 修改点

#### C++语言编写：

全程用C++语言编写，并采用了一些智能指针，来确保AST树在构建和转换过程中的内存安全。

#### C++ AST：

原项目中是完成了 Lisp风格的AST 到 JS风格的AST 的转换（Lisp AST -> C++ AST），而在本项目中，则写了一种C++风格的AST设计，实现了Lisp AST -> C++ AST的转换。

#### 增加调试输出：

增加了一些调试输出函数，可以更方便地观察到编译器每一阶段的输出。

---

### Demo

输入： ```(add 2 (subtract 4 2))```

得到输出：

```text
----------------------Tokens----------------------
token: paren,(
token: name,add
token: number,2
token: paren,(
token: name,subtract
token: number,4
token: number,2
token: paren,)
token: paren,)
-----------------------ASTs-----------------------
Program（Lisp Style AST）
  CallExpression: add(
    NumberLiteral: 2
    CallExpression: subtract(
      NumberLiteral: 4
      NumberLiteral: 2
    )
  )
-----------Here can traverse ASTs by the traverser-----------
Entering Program
Entering CallExpression
Entering NumberLiteral
Entering CallExpression
Entering NumberLiteral
Entering NumberLiteral
----------------------New ASTs-----------------------
Entering Program
Entering CallExpression
Entering NumberLiteral
Entering CallExpression
Entering NumberLiteral
Entering NumberLiteral

NewProgram (Cpp Style AST，the new AST)
  ExpressionStatement (Ends with ';')
    CallExpression: add(
      NumberLiteral: 2
      CallExpression: subtract(
        NumberLiteral: 4
        NumberLiteral: 2
      )
    )
------------------- Generated Code-----------------------
add(2,subtract(4,2));


--------------------------------
|    Compile Function TEST!    |
--------------------------------
Entering Program
Entering CallExpression
Entering NumberLiteral
Entering CallExpression
Entering NumberLiteral
Entering NumberLiteral
add(2,subtract(4,2));
```
---
![License: CC BY 4.0](https://img.shields.io/badge/License-CC%20BY%204.0-lightgrey.svg)
