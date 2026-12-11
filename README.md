# OOP Foundations — C++

A curated collection of my Object-Oriented Programming (OOP) coursework and practice programs in C++. The repository preserves the original learning-stage implementations and groups them by the concepts they explore.

## Repository contents

| Topic | Programs | What they demonstrate |
|---|---:|---|
| Classes and objects | 2 | Class members, member functions, simple object behaviour |
| Operator overloading | 1 | Overloading the `+=` operator for a user-defined class |
| Inheritance and polymorphism | 3 | Base/derived classes, virtual functions, runtime dispatch, and pointer-based examples |
| Templates | 1 | A class template holding values of two types |
| Exception handling | 1 | An attempt at a custom exception for distance validation |
| File handling and classes | 2 | Contact records, parsing, and file-backed phonebook attempts |
| OOP mini-projects | 2 | Warehouse inventory, product/order handling, inheritance, and file persistence attempts |
| **Total** | **12** | |

## Folder structure

```text
 oop-foundations-cpp/
 ├── 01-classes-and-objects/
 ├── 02-operator-overloading/
 ├── 03-inheritance-and-polymorphism/
 ├── 04-templates/
 ├── 05-exception-handling/
 ├── 06-file-handling-and-classes/
 ├── 07-oop-mini-projects/
 ├── CODE_REVIEW.md
 ├── SOURCE_INVENTORY.md
 ├── .gitignore
 └── README.md
```

## How to compile

Most programs are standalone C++ files. With GCC, compile an individual file from its folder using:

```bash
g++ -std=c++17 filename.cpp -o program
./program
```

On Windows, run the resulting executable as `program.exe`. The Windows warehouse program uses `windows.h` and `Sleep()`, so it requires a compatible Windows compiler/toolchain. Some programs have known compile-time or runtime issues; check [CODE_REVIEW.md](CODE_REVIEW.md) before running them.

## Notes about the code

- These files represent coursework and practice from my OOP learning period.
- The source code is intentionally kept close to the submitted/original versions; known issues are documented rather than silently hidden.
- A successful syntax check does not guarantee correct runtime behaviour.
- The two phonebook files are related attempts at the same general task, and the two warehouse files are separate implementations/versions in the source collection.

## Learning focus

The collection reflects hands-on practice with core C++ OOP ideas: modelling data with classes, using constructors and member functions, working with inheritance and virtual functions, managing objects through pointers, and combining classes with file operations in small projects.
