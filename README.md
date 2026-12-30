# C++ Modules 00 to 09

Ten modules of exercises that cover object-oriented programming in C++98, from the first class to the containers of the standard library.

| Module | Topic | Exercises |
| --- | --- | --- |
| 00 | Classes and streams | Megaphone, phone book with 8 contacts, bank account class |
| 01 | Memory, references, pointers to member functions | Zombies on the stack and the heap, weapons, text replacement in a file, log filter |
| 02 | Operator overloading | Fixed-point number class, point inside a triangle |
| 03 | Inheritance | Robots, up to a class with two parents (virtual inheritance) |
| 04 | Polymorphism | Animals with deep copies, abstract class, interfaces |
| 05 | Exceptions | Bureaucrats who sign and execute forms |
| 06 | Casts | Text to `char`, `int`, `float` and `double`, pointer serialization, type identification |
| 07 | Templates | `swap`, `min` and `max`, function applied to an array, `Array` class |
| 08 | Containers and iterators | Search in a container, shortest and longest span, stack with iterators |
| 09 | Standard library | Bitcoin value by date, reverse Polish calculator, merge-insertion sort |

## Build and run

You need `make` and a C++ compiler. Each exercise has its own folder and Makefile:

```bash
git clone https://github.com/Alibababs/CPP-Module-00-09.git
cd CPP-Module-00-09/module09/ex01
make
./RPN "8 9 * 9 - 9 - 9 - 4 - 1 +"
# 42
```

Many exercises build a program called `a.out` that runs a set of tests:

```bash
cd ../../module08/ex01
make
./a.out
```

`module01/ex06` needs Clang, because GCC treats its `switch` as an error:

```bash
make CPP=clang++
```

## A few exercises to look at

**`module06/ex00`: conversion of a literal**

```text
$ ./a.out 42.0f
char: '*'
int: 42
float: 42.0f
double: 42.0
```

**`module09/ex00`: value of an amount of bitcoin on a given date**

The program stores the prices of `data.csv` in a `std::map` and uses the closest earlier date when a day is missing.

```bash
./btc input.txt
```

**`module09/ex02`: merge-insertion sort**

The program sorts the same numbers with `std::vector` and `std::deque`, then compares the times.

```bash
./PmergeMe $(shuf -i 1-100000 -n 3000)
```

## Rules of the modules

- C++98, compiled with `-Wall -Wextra -Werror`
- Classes in orthodox canonical form from module 02: default constructor, copy constructor, assignment operator and destructor
- Containers and algorithms of the standard library only from module 08
