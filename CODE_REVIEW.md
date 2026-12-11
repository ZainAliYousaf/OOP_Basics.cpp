# Code Review — OOP Foundations

This review describes the source as supplied. Files are not silently repaired. Compilation checks were run with GCC using `-std=c++17 -Wall -Wextra -fsyntax-only` in a Linux environment. A Windows-only dependency is reported separately. Compiler success means syntax checking passed; it does not mean the program is logically correct or safe at runtime.

## File-by-file review

### 01 — Classes and objects

**`employee_class_basics.cpp`** (original: `OOP 1.cpp`)
- **Purpose:** Defines an `employee` class with data members and member functions, then creates an object and calls its methods.
- **Concepts:** Classes, objects, public data members, out-of-class member-function definition.
- **Issue:** `setData()` assigns values to its local parameters rather than the object's `a`, `b`, and `c` members. The members therefore remain uninitialized and `getData()` reads indeterminate values. The `this` pointer or different parameter names would be needed to assign the members.
- **Compile check:** Passed with warnings about parameters being set but unused.

**`bike_class_simulation.cpp`** (original: `bike.cpp`)
- **Purpose:** Models a bike with start/stop, speed changes, steering angle changes, and a menu-driven rider loop.
- **Concepts:** Class state, member functions, encapsulation at a basic level, object interaction.
- **Issues:** `speed`, `angle`, and `status` are not initialized in a constructor, so the first speed/angle calculations use indeterminate values. The right-turn logic clamps at 360 rather than wrapping around; the left-turn wrap calculation is also questionable. There is no explicit invalid-choice message.
- **Compile check:** Passed. Runtime behaviour is unreliable until members are initialized.

### 02 — Operator overloading

**`read_pages_operator_plus_equal.cpp`** (original: `operator overloading.cpp`)
- **Purpose:** Reads pages and days for two `Read` objects, adds their values using `+=`, and displays the combined totals.
- **Concepts:** Default constructor, operator overloading, object state.
- **Issues:** `operator+=` takes its argument by value and returns `void`; the conventional compound-assignment interface is usually a `const` reference parameter and a reference to the modified object. This is a design improvement, not a compile error.
- **Compile check:** Passed.

### 03 — Inheritance and polymorphism

**`animal_polymorphism_with_pointers.cpp`** (original: `pointers.cpp`)
- **Purpose:** Combines several pointer demonstrations with an `Animal` base class and `Dog`/`Cat` derived classes whose sound functions are called through base-class pointers.
- **Concepts:** Inheritance, virtual functions, runtime polymorphism, object pointers, pointer arithmetic, dynamic allocation, pointer-to-pointer.
- **Issues:** `Animal` has a virtual function but no virtual destructor; deleting derived objects through `Animal*` can cause undefined behaviour. The dynamically allocated result returned by `sum()` is never deleted, and the five allocations in `ptrarr` are never freed. `cout << Result` prints an address rather than the pointed-to sum; it should dereference the pointer to display the value.
- **Compile check:** Passed with warnings about deleting polymorphic objects through a base class without a virtual destructor.

**`shape_virtual_function_demo.cpp`** (original: `pointers2.cpp`)
- **Purpose:** Creates `Circle` and `Square` objects through a `Shape*` array and calls their virtual `draw()` methods.
- **Concepts:** Inheritance, virtual functions, base-class pointers, runtime polymorphism.
- **Issues:** Only indices 0 and 1 are initialized, but the loop accesses all four array elements. The final two calls dereference uninitialized pointers. The allocated objects are never deleted, and `Shape` should have a virtual destructor if derived objects are deleted through base pointers.
- **Compile check:** Passed; the main issue is runtime memory safety.

**`polymorphism_examples_comment_only.cpp`** (original: `polymorphism.cpp`)
- **Purpose:** Contains commented-out examples for dynamically allocated `Person` objects and an abstract `Animal` class with `Dog` and `Cat` implementations.
- **Concepts shown in comments:** Abstract classes, pure virtual functions, overriding, pointers to objects.
- **Important note:** All example code is inside a block comment. This translation unit has no active demonstration and effectively does nothing.
- **Compile check:** Passed as an empty program source; this is not evidence that the commented examples were compiled.

### 04 — Templates

**`generic_pair_template.cpp`** (original: `final.cpp`)
- **Purpose:** Defines `Pair<T1, T2>` and demonstrates storing and retrieving an `int` and a `double`.
- **Concepts:** Class templates, template parameters, constructor initialization list.
- **Note:** The file also contains a commented-out `Counter` example for copy construction and operator overloading. The active program is the generic `Pair` demonstration.
- **Compile check:** Passed.

### 05 — Exception handling

**`distance_custom_exception_attempt.cpp`** (original: `exception handling.cpp`)
- **Purpose:** Attempts to validate inches in a `Distance` class and handle an invalid-inches exception.
- **Concepts intended:** Constructors/destructors, validation, custom exception types, `throw`/`try`/`catch`.
- **Compile issues:** The exception type is referenced before a valid declaration; the throw expression is malformed; the exception class inheritance uses invalid syntax (`std:Distance`); and the catch block does not correctly catch the custom exception type.
- **Compile check:** Failed. Keep it as an original learning attempt, but do not present it as a working exception-handling example.

### 06 — File handling and classes

**`phonebook_file_handling.cpp`** (original: `phonebook.cpp`)
- **Purpose:** Defines `contact` and `phone_book` classes, attempts to load comma-separated contact records, and displays them.
- **Concepts:** Classes, arrays of objects, string parsing, file streams, record construction.
- **Issues:** `fin.open("file_path")` opens a literal filename rather than the supplied parameter. The `while (!fin.eof())` pattern can process an invalid/extra record. There is no check that the file opened successfully or that the fixed-size array capacity is respected. The display loop uses `phone_book_size - 1`, which omits a record. The sample file `test.csv` is not included in this source collection.
- **Compile check:** Passed with an unused-parameter warning; the file-loading logic still needs correction and a suitable input file.

**`phonebook_file_handling_incomplete.cpp`** (original: `Azib.cpp`)
- **Purpose:** Another phonebook attempt with contact fields and CSV-like parsing.
- **Concepts:** Classes, file input, string parsing, custom exception idea.
- **Compile issues:** The loader calls `build_contact()` but the declared function is misspelled `build_contac()`. The `throw` statement is incomplete. The loader also opens the literal string `"file_path"`; the contact name is not populated; and the fixed-size contact array is not bounds-checked.
- **Compile check:** Failed.
- **Relationship:** This is related to `phonebook_file_handling.cpp`, but it is not an exact duplicate; it is a separate incomplete version.

### 07 — OOP mini-projects

**`warehouse_management_system_windows.cpp`** (original: `Ware house project.cpp`)
- **Purpose:** A warehouse/order management console program with `Product`, `Warehouse`, and `Order` classes. It supports adding products, updating stock/prices, displaying inventory, and processing orders. It also includes a console title animation.
- **Concepts:** Classes, constructors, encapsulation, object ownership with pointers, arrays, exceptions, file streams, class collaboration.
- **Issues:** The source includes `windows.h` and uses `Sleep()`/`system("CLS")`, making it Windows-specific. `saveinventory()` and `loadinventoy()` ignore their filename parameter and use the literal `"warehouse"`. The loader reads values but does not rebuild the warehouse inventory; it also declares a local `itemcount` that shadows the member. In `main()`, `updatestock(4, ...)` requests an ID that was not added, so it throws and exits the `try` block before later operations run. The order class stores a price but stock processing does not use it. The source's load function name is misspelled `loadinventoy`.
- **Compile check:** Could not be checked with this Linux GCC environment because `windows.h` is unavailable. This is a platform limitation, not proof that the source fails under a Windows compiler.

**`warehouse_inventory_and_orders.cpp`** (original: `Moeez.cpp`)
- **Purpose:** Implements an inventory and order system with `Item`, `PerishableItem`, `Warehouse`, and `Order` classes. It demonstrates stock updates, item lookup, perishable-item inheritance, and order processing.
- **Concepts:** Inheritance, constructors, dynamic allocation, arrays of base-class pointers, class composition/collaboration, exceptions, file streams, `std::pair`.
- **Issues:** `saveInventory()` and `loadInventory()` use the literal `"filename"` rather than the parameter. `loadInventory()` resets `itemCount` without first releasing existing inventory pointers, which can leak memory. The base class has no virtual destructor even though it is used polymorphically. `PerishableItem::display()` hides rather than overrides a virtual base function because `Item::display()` is not virtual. The `Order::processOrder()` operation updates items one at a time; a later failure can leave earlier stock changes applied.
- **Compile check:** Passed with warnings for unused filename parameters; runtime file persistence is not correct as written.

## Compilation summary

| Result | Files |
|---|---:|
| Syntax check passed | 9 |
| Compile errors | 2 |
| Platform-specific dependency prevented check | 1 |
| **Total reviewed** | **12** |

The nine syntax-check passes include `polymorphism_examples_comment_only.cpp`, which has no active code. `warehouse_management_system_windows.cpp` was not counted as a compile failure because the Linux environment lacks the Windows header it requires.

## Recommended improvement order

1. Initialize class data members and correct `employee::setData()` and the bike state.
2. Fix the shape pointer-array bounds and add safe polymorphic destruction.
3. Correct phonebook filename handling, input-loop logic, and array bounds.
4. Repair the custom exception example and make the thrown/caught type consistent.
5. Fix warehouse file persistence and validate order/stock updates before applying them.
6. Improve memory ownership and use virtual destructors for polymorphic base classes.

These are review recommendations. The repository keeps the supplied source versions unchanged so the learning progression remains visible.
