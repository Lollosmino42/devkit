# Update Logs

### Patch 4

+ Fixed some things in C++ mode

### Patch 3

+ Added some missing features in `DktStack`
+ Added `dkt_str_reserve` to replace `_dkt_str_realloc`
+ Rewrote `dkt_str_reverse`

### Patch 2

+ New error `DKT_ERROR_PTR_ALIASING` for pointer aliasing/overlap where it should not happen.
+ Patched some function signatures using `const <type> *` and causing UB.
+ Patched `DEVKIT_MATH` functions missing debug checks.
+ Changed some comments, many multi line comments converted to single line.
+ Removed outdated prefix-stripped #define's for `DktMatrix`
+ `DktMatrix` is now indexable like `DktVector` (deleted operator is now available)
+ `dkt_view_at` is now bounds-checked
+ Added `_dkt_view_end` to access the end pointer of a view without triggering an 'out of bounds' error
+ Added a few functions to `DktStack` and `DktList`:
	`dkt_list_at`, `dkt_list_at_const`, `dkt_list_back`, `dkt_list_back_const`, `dkt_stack_top_const`
+ `dkt_view_iterator` and other '*_iterator' functions are not "hidden" anymore:
	`_*_iterator` -> `*_iterator`
+ Changed some `DktView` function names to be more appropriate:
	`dkt_view_copy` -> `dkt_view_replace`
	`dkt_view_copy_array` -> `dkt_view_replace_ptr`
+ Fixed some `DktMatrix` functions that were completely wrong. 
+ UPDATE_LOGS corrections

### Patch 1

+ ???

## Snapshot 9

+ `devkit.h` now detects your C/C++ standard and tells you if it is supported or not
+ New struct `DktStack`
+ New struct `DktMap`
+ Improved assertions, that come with DEVKIT_DEBUG, with proper error messages
+ More C++ bindings for `DktMatrix` and `DktVector`
+ Removed `DEVKIT_STATIC` because it didn't work and caused issues at compilation
+ Added "container annotations" (macros) to suggest what type the container is storing.

## Snapshot 8

+ Added new `DktIterator` interface to replace `DktIterable`. Foreach implementation is now much better.
+ Added `release` functions to structs to release ownership of memory when copying the struct.
+ `devkit.h` has now intentional C++ compatibility.
+ `DktVector`, `DktMath` and `DktString` conversion to `DktView` is removed (with functions) as it is unreasonable.
+ Improved `DktString` compatibility with C-strings. Replaced `DktStringBuffer` with `DktString`.
+ New struct `DktSet`

## Snapshot 7

+ New flag `DEVKIT_NO_FOREACH` to disable the 'enhanced for' feature if not needed
+ New flag `DEVKIT_STATIC` to include a static implementation of devkit
+ New struct `DktHeap`

## Snapshot 6

+ `devkit_math.h` header moved inside `devkit.h`, accessible through flags `DEVKIT_MATH` and `DEVKIT_MATH_IMPLEMENTATION`
+ Added `DktView` type which acts as a base type for collections in devkit (`DktList`, `DktArray`)
+ Updated some names
+ Added functions to convert other specific structs (like `DktString` and math structs) to a `DktView`

## What about older versions?

Update log did not exist before snapshot 6. 
There also was a time when devkit was not a single header library.
