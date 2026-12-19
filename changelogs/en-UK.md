# Changelog
## v0.47.0 - 2026-12-19
`Added`
- C
    - `fayl`
        - Added the `directory_fill` function.
        - Added the `path_configuration` function.
    - `docs`
        - Added the `path.h.0` manual page.
## v0.46.0 - 2026-12-14
`Added`
- CPP
    - `fayl`
        - Added the `suffix_t` type.
        - Added the `suffix` method for the `path_t` type.
        - Added the `root` method to the `directory_t` type.
        - Added the `collect` method to the `directory_t` type.

`Changed`
- CPP
    - `collections`
        - The `at` method for the `slice_t` type now returns a `const pointer`.
## v0.45.0 - 2026-11-29
`Added`
- CPP
    - Added the `NotImplementedError` exception.
    - `collections`
        - Added `slice_t` type.
        - Added `view_t` type.
        - The `collect` method has been added for the `array_t` type.
        - A `virtual` default `destructor` has been added to the `collection_t` interface.

`Changed`
- CPP
    - `collections`
        - The `array_t` type now uses a `std::unique_ptr` instead of a `raw` pointer. This is to better `strengthen` the `move` semantics within the arrray.
        - The `append` method for the `collection_t` interface now takes in a `temporary` &mdash; or `owned` &mdash; `reference`.
        - The `append` method for the `array_t` type now takes in a `temporary` &mdash; or `owned` &mdash; `reference`.
        - The `append` method for the `dynamic_array_t` type now takes in a `temporary` &mdash; or `owned` &mdash; `reference`.
        - The `at` method for the `collection_t` interface now returns a `const` &mdash; or `view` &mdash; pointer to the internal data. This is more aligned with `ownership` of the internal data.
        - The `at` method for the `array_t` type now returns a `const` &mdash; or `view` &mdash; pointer to the internal data. This is more aligned with `ownership` of the internal data.
        - The `at` method for the `dynamic_array_t` type now returns a `const` &mdash; or `view` &mdash; pointer to the internal data. This is more aligned with `ownership` of the internal data.
        - The `array_t` now implements the new `view_t` interface.
        - The `dynamic_array_t` now implements the new `view_t` interface.
        - The `default` constructor for the `array_t` type has been marked as `explicit`.
        - The `at` method for the `collection_t` interface has been marked as `noexcept`. This is due to the fact that `nullptr` is used as a `failure` case instead of an `exception`.
        - The `at` method for the `array_t` type has been marked as `noexcept`. This is due to the fact that `nullptr` is used as a `failure` case instead of an `exception`.
        - The `at` method for the `dynamic_array_t` type has been marked as `noexcept`. This is due to the fact that `nullptr` is used as a `failure` case instead of an `exception`.
        - The `size`, `is_empty`, and `is_full` methods for the `array_t` type is now marked as `constexpr`; they are no longer marked as `virtual`.
        - All documentation has been updated.

`Deprecated`
- C
    - `fayl`
        - All `files.h` `types` and `functions` have been marked as `deprecated`.

`Removed`
- CPP
    - The previously `deprecated` `loader.hpp` file has been removed.
    - `collections`
        - The `protected` `_delete` method and `destructor` has been removed for the `array_t` type. This is due to the fact that a `default` destructor can be `implemented` by the `compiler`.

`Fixed`
- CPP
    - The `OverflowError` and the `UnderflowError` now correctly inherit from the `ValueError` instead of a base `Exception` in the implementation.
    - `fayl`
        - `OverflowError` no longer uses its name in its message when `resizing` a `directory`.
## v0.44.0 - 2026-11-16
`Deprecated`
- CPP
    - `loader`
        - Due to its redundancy, `loader.hpp` has been marked for deprecation.

`Removed`
- CPP
    - `exception`
        - Due to its redundancy, all `string view` construstors for `all` exceptions have been removed.
    - `version`
        - The `parse` function has been removed.
## v0.43.0 - 2026-10-27
`Added`
- C
    - `memory`
        - Added the `heap` memory allocator.
        - Added the `file` memory allocator.
        - Added the `memory` allocator abstraction.
    - `attributes`
        - Added the `ATTRIBUTE` macro.
        - Added the `DEPRECATED` macro.
        - Added the `UNUSED` macro.
        - Added the `TODO` macro.
        - Added the `TODO_FUNCTION` macro.
        - Added the `UNREACHABLE` macro.
        - Added the `PACKED` macro.
        - Added the `PACKED_BEGIN` macro.
        - Added the `PACKED_END` macro.
        - Added the `NORETURN` macro.
    - `collections`
        - `string_builder`
            - Added the `string_builder_from` function.
        - `string_view`
            - Added the `string_find` function.
    - `numeric`
        - Added the `NUMERIC_MIN` macro.
        - Added the `NUMERIC_MAX` macro.
        - Added the `NUMERIC_CLAMP` macro.
    - `flag`
        - Added positional argument suport.
        - Added the `flag_arguments_at` function.
        - Added the `flag_arguments_count` function.
        - Added the `flag_arguments` function.
- CPP
    - `exceptions`
        - Added the `KeyError` exception.
    - `collections`
        - Added the `doc.hpp` header file.

`Changed`
- C
    - `logger`
        - The logger now uses the `heap` allocater rather than `malloc/free`.
    - `collections`
        - `string_builder`
            - `string_builder_extend` no longer crashes if the given `items` is `NULL`. Instead, the function simply returns without changing the structure.
            - `string_builder_at` no longer crashes if the given `index` is outside of the structures bounds. Instead, the function simply returns `NULL`.
            - All documentation has been updated.
        - `string_view`
            - `string_chop_by_delimeter` now accepts a `char_t` instead of a `char`.
            - All documentation has been updated.

`Removed`
- CPP
    - Due to the macros defined within the header file being not `c++` specific, the `numeric.hpp` header file.
## v0.42.0 - 2026-09-13
`Changed`
- C
    - `flag`
        - All library functions have been made `const-correct`.
        - The function `flag_uint64_range` now checks if the range has been set more than once and fails if this condition is true.
        - All `scan` functions have been made more robust.
        - The static buffer backing the flag parsing has been removed.
        - The `help` flag now exits with a `success` error code rather than failure. This is more conceptually accurate.
        - All includes have been updated.
        - All documentation has been updated.

- CPP
    - `entry`
        - Due to the fact constructing a default path contains the current directory, constructing a default entry now has the `DIRECTORY` type instead of `NONE`.
        - All entry constructor overloads now assign the correct type at construction time.
        - The `move` method now does existance checks and type checks. These checks can throw a respective exception.
        - The `to_string` method now returns the `path` string rather than the string representation of the `content`.
        - All documentation has been updated.
        - All includes have been updated.
## v0.41.0 - 2026-09-13
`Added`
- CPP
    - Added a new `OverflowError`.
    - Added a new `UnderflowError`.

`Changed`
- CPP
    - `exception`
        - `Exception` is now a `printable_t`.

A new `Exception` hierarchy has been defined:
```mermaid
classDiagram
class Exception {}
class AllocationError {}
class ValueError {}
class IndexError {}
class OutOfRangeError {}
class UnderflowError {}
class OverflowError {}
class UnreachableError {}
class FileNotFoundError {}
class FileExistsError {}
class IOError {}

Exception <|-- AllocationError
Exception <|-- ValueError
Exception <|-- IndexError
Exception <|-- UnreachableError
Exception <|-- FileNotFoundError
Exception <|-- FileExistsError
Exception <|-- IOError

ValueError <|-- UnderflowError
ValueError <|-- OverflowError

IndexError <|-- OutOfRangeError
```
## v0.40.0 - 2026-09-12
`Added`
- CPP
    - Added `MIN` macro.
    - Added `MAX` macro.
    - Added `CLAMP` macro.
    - `directory`
        - Added the `directory_t` type.

`Changed`
- C
    - All documentation has been updated.
- CPP
    - All documentation has been updated.
## v0.39.0 - 2026-09-12
`Added`
- CPP
    - `printable`
        - The `operator<<` overload has been added.
        - The `std::FILE` overload for the `print` function has been added.
        - The `std::ostream` overload for the `print` function has been added.
        - The `println` function has been added.
        - The `std::FILE` overload for the `println` function has been added.
        - The `std::ostream` overload for the `println` function has been added.
## v0.38.0 - 2026-09-10
`Changed`
- C
    - The `directory` header has been moved to the `fayl` folder.
    - The `entry` header has been moved to the `fayl` folder.
    - The `files` header has been moved to the `fayl` folder.
    - The `path` header has been moved to the `fayl` folder.
- CPP
    - The `entry` header has been moved to the `fayl` folder.
    - The `path` header has been moved to the `fayl` folder.

`Fixed`
- C
    - The `_set_locale` function has been moved so that `logger` now compiles.
## v0.37.0 - 2026-09-10
`Added`
- CPP
    - `version`
        - Added all comparison operator overloads.

`Changed`
- C
    - `version`
        - The numeric version properties are now a `uint8_t` instead of a `size_t`.
        - The `version_print` function is now more simple.
        - Any function that increments any numeric property now does bounds checking; which means they can now exit with a `ValueError`.
- CPP
    - `version`
        - `version_t` now inherits from `printable_t`.
        - The numeric version properties are now a `uint8_t` instead of a `size_t`.
        - The `to_string` function is now more simple.
        - Any function that increments any numeric property now does bounds checking; which means they can now throw a `ValueError`. They are now no longer marked as `noexcept`
        - The `name` method now returns a `view` into the name property.
        - The `description` method now returns a `view` into the description property.
## v0.36.0 - 2026-09-10
`Changed`
- CPP
    - `collections`
        - `array`
            - The `array` type has been modified to be more robust. This should not change any overt behaviour.
## v0.35.0 - 2026-09-09
`Added`
- C
    - `collections`
        - `directory`
            - Added the `directory_empty` function.

`Changed`
- C
    - `files`
        - The `linux` version has now been implemented.
        - `files_fit` has been made more semantically correct.
        - The heap allocation and string copying in the `windows` implementation has been made less `os-specific`.
        - All includes have been updated.
        - All documentation has been updated.
## v0.34.0 - 2026-09-09
`Added`
- C
    - `collections`
        - `entry`
            - Added the `entry_init_as` constructor.
        - `string_builder`
            - Add the `string_builder_append_data` function.
- CPP
    - `collections`
        - `entry`
            - Added the `type_t` constructor overload.
            - Added the `path_t` and `type_t` constructor overload.
            - Added a `path` setter.
            - Added a `content` getter and setter.

`Changed`
- C
    - `collections`
        - `entry`
            - The names of the type enums have been changed to `*_ENTRY_TYPE`; such as `FILE_ENTRY_TYPE` for example.
            - `entry_read` now takes advantage of a buffered read.
            - `entry_read` now has more strict error handling; i.e checking for a file type.
            - `entry_write_content_to_path` now has more strict error handling; i.e checking for buffer overflow.
            - All switch-cases dealing with `file_type_t` now uses `NONE_ENTRY_TYPE`, &mdash; or `NONE` &mdash; as a default case.
            - `entry_size` now accurately evaluates the size of the file on the disk rather than just returning the size of the content buffer.
            - All documentation has been updated.
            - All includes have been updated.
        - `string_builder`
            - All documentation has been updated.
- CPP
    - `collections`
        - `entry`
            - All constructor overloads that do not take in a `path_t` parameter are no longer marked with `noexcept`. This is due to any `path_t` constructor throwing an exception.
            - The `type_to_string` is now marked as `constexpr`.
            - The `path_t` getter now returns a view to a `path_t`.
            - The `size` getter is no longer marked as `noexcept`.
            - The `is_empty` method is no longer marked as `noexcept`.
            - The `write_content_to_path` function now contains more strict error handling.
            - The `copy` method now uses `os-specific` implementations.
            - The `read` method now takes advantage of a buffered read.
            - The `move` method now uses a standardize implementation.
            - The `remove` method now throws if the entry is not a file.
            - All documentation has been updated.
            - All includes have been updated.
## v0.33.0 - 2026-09-08
`Added`
- C
    - `collections`
        - `string_builder`
            - Added `MIN` macro.
            - Added `MAX` macro.
            - Added `CLAMP` macro.

`Changed`
- C
    - `collections`
        - `string_builder`
            - `string_builder_find` now returns a `ptrdiff_t`.
            - `string_builder_fit` can now panic with an `AllocationError`.
            - `string_builder_resize_by` can now panic with an `OverflowError`.
            - All documentation has been updated.
## v0.32.0 - 2026-09-08
`Added`
- CPP
    - `printable`
        - Added the `print` method.
    - `path`
        - Added all permutations of `string` to `path` `operator/` concatenation overloads.

`Changed`
- C
    - `path`
        - The main path structure is now a sized buffer string.
        - All functions now no longer use a global buffer.
        - `path_init` now obtains the full current working directory rather than simply `.`. Due to this change, this function might panic with an error.
        - Due to changes in logic, `path_from` may panic.
        - On `windows`, if the console `input` and `output` are not set to unicode, both the `path_init` and `path_from` set the console `input` and `output` to support unicode.
        - All documentation comments have been updated.
- CPP
    - `path`
        - The main path structure is now a sized buffer string.
        - All functions and methods now no longer use a global buffer.
        - The default constructor now obtains the full current working directory rather than simply `.`. Due to this change, this constructor might throw an exception.
        - Due to changes in logic, the `string` constructor overload may throw an exception.
        - Due to changes in logic, the `filename` method may throw an exception.
        - On `windows`, if the console `input` and `output` are not set to unicode, both the default constructor and the `string` constructor overload set the console `input` and `output` to support unicode.
        - All documentation comments have been updated.

`Fixed`
- C
    - `path`
        - The logic bug within the `posix` implementation of the `path_exists` function has been fixed.
- CPP
    - `path`
        - The logic bug within the `posix` implementation of the `exists` method has been fixed.
## v0.31.0 - 2026-09-05
`Added`
- CPP
    - `logger`
        - Added `name` and `level` getters.
        - Added `name` and `level` setters.

`Changed`
- C
    - `logger`
        - The `logger_init` constructor now returns `NULL` in the case of a failed allocation, rather than exiting with an error.
        - The `lltostr` function now returns `NONE` in the case of an invalid `level_t` parameter, rather than exiting with an error.
        - All setup methods now return a boolean, rather than exiting with an error.
        - `logger_delete` now accepts a double pointer due to ownership issues.
        - In the case that a `timestamp` can not be set, `__publish_message` now no longer publishes a message with a timestamp. All other behaviour is the same.
- CPP
    - `logger`
        - The `lltostr` function now returns `NONE` in the case of an invalid `level_t` parameter, rather than exiting with an error.
        - All setup methods now return a boolean, rather than exiting with an error.
        - `close` is now a public method rather than a friend function.
        - In the case that a `timestamp` can not be set, `__publish_message` now no longer publishes a message with a timestamp. All other behaviour is the same.
        - `output_count` is now a private member variable, instead of being global.

`Removed`
- CPP
    - `logger`
        - The default destructor has been removed. The `close` method will now have to be called explicitly.
## v0.30.0 - 2026-09-04
`Added`
- C
    - `loader`
        - Added the generic `library_t` type.
        - Added the generic `function_t` type.
        - Added the `library_error` function.
- CPP
    - `loader`
        - Added the generic `library_t` type.
        - Added the generic `function_t` type.
        - Added the `library_error` function.

`Changed`
- C
    - `loader`
        - To simplify the responsibility of the library, each of the functions no longer exit. If a failure state occurs, each of the functions return either `false` or `NULL`.
        - `library_load` now returns the more generic `library_t` instead of just a `void` pointer.
        - `library_function` now returns the more generic `function_t` instead of just a `void` pointer.
        - `library_delete` has been renamed to `library_close`.
- CPP
    - `loader`
        - To simplify the responsibility of the library, each of the functions no longer exit. If a failure state occurs, each of the functions return either `false` or a `nullptr`.
        - `library_load` now returns the more generic `library_t` instead of just a `void` pointer.
        - `library_function` now returns the more generic `function_t` instead of just a `void` pointer.
        - `library_delete` has been renamed to `library_close`.
## v0.29.0 - 2026-09-04
`Added`
- C
    - `collections`
        - `string`
            - Added basic `UTF-8` support.
            - The `string_is_valid_utf8()` function has been added.
            - The `string_utf8_length()` funtion has been added.
            - The `string_is_null()` function has been added.
            - The `STRING_NOT_FOUND` sentinel value has been added.

`Changed`
- C
    - `collections`
        - `string`
            - To more closely align with the conventions of the library, the `string_from_literal()` function has been renamed to simply `string_from()`.
            - Due to a basic typographic error, the `string_chop_by_delimetre()` function has been renamed to `string_chop_by_delimiter()`.
            - To more closely align with `unicode` support, all `search` and `comparison` functions are now explicitly `byte-oriented`.
            - `string_chop_by_delimiter()` now leaves the original string empty when the delimiter is not found.
            - `char_t` is now defined as an `unsigned char`.

`Removed`
- C
    - `collections`
        - `string`
            - Removed the `string_length` function.
## v0.28.0 - 2026-09-03
`Added`
- C
    - All include traces have been added.
- CPP
    - All include traces have been added.
    - `path`
        - The `filename` and `extension` methods have been added.

`Changed`
- C
    - Removed `windows.h` from all files in favour of the more specific includes needed within the library.
    - `logger`
        - Within the `log` function, in the unlikely case of an unknown logging level being passed into the function, the message will not be logged.
    - `collections`
        - `string_builder`
            - In the function `string_builder_fit`, if the capacity of the string builder is `less than or equal` to the current size, the function does nothing. This is to avoid an additional allocation.
- CPP
    - Removed `windows.h` from all files in favour of the more specific includes needed within the library.
    - `path`
        - The `absolute` method no longer throws an exception if the path does not exist.

`Fixed`
- C
    - `logger`
        - The previously private static variable `output_count`, has been added to the logger structure. All previous behaviour remains the same.
- CPP
    - `logger`
        - The previously private static variable `output_count`, has been added to the logger structure. All previous behaviour remains the same.
    - `path`
        - The `parent` method no longer uses the absolute path.
## v0.27.0 - 2026-07-24
`Added`
- C
    - `collections`
        - `string`
            - Added `unicode` support.
            - Added the `string_length` function.
## v0.26.0 - 2026-07-20
`Added`
- C
    - `collections`
        - Added `string_empty` function.

`Changed`
- C
    - `path`
        - The function `path_get_parent` no longer needs the absolute path.
    - `collections`
        - The `string_builder` structure is no longer heap allocated. Its underlying array is still heap allocated.
        - The content of `entry_t` is no longer a pointer. The content still needs to be deallocated.
## v0.25.0 - 2026-06-12
`Removed`
- C
    - Removed `directory_read`. The `files_t` interface will be used in its place.
## v0.24.0 - 2026-06-12
`Changed`
- C
    - All structures have been stack allocated where applicable.

`Removed`
- C
    - Removed `entry_delete`. To deallocate the entry content, use `string_builder_delete`.
    - Removed `directory_to_string`.
## v0.23.0 - 2026-04-04
`Changed`
- C
    - Renamed `logger_new` to `logger_init` to better fit within conventions.
    - `pasb` no longer checks if the given path exists.

`Fixed`
- C
    - `logger_new` now allocates the correct amount of memory for the logger.
## v0.22.0 - 2026-03-30
`Changed`
- Implementations of some methods and functions have changed. Hopefully, all previous behaviours should still be the same.
## v0.21.0 - 2026-03-20
`Changed`
- Removed buffer implementations.
## v0.20.0 - 2026-03-16
`Added`
- C
    - Added `path_filename` function.
    - Added `path_extension` function.
## v0.19.0 - 2026-03-16
`Added`
- CPP
    - Added `entry` module.
## v0.18.0 - 2026-03-16
`Added`
- CPP
    - Added `loader` module.
    - Added `FileExistsError` exception.
## v0.17.0 - 2026-03-16
`Added`
- CPP
    - Added `printable_t` interface.
    - Added both the `parent` and `root` methods for `path_t`.
    - Added all getters and setters for private properties for `version_t`.

`Changed`
- CPP
    - All public properties are now private in `version_t`.
## v0.16.0 - 2026-03-14
`Added`
- C
    - `collections`
        - Added `string_builder_find`.
        - Added `string_builder_items`.
    - Added `path_get_root`.
## v0.15.0 - 2026-03-13
`Added`
- C
    - `collections`
        - Added `directory_to_string`.
        - Added `entry_to_string`.
- CPP
    - `collections`
        - Added the `is_full` methos for `sized_t`.
        - Added the `is_full` method for `array_t`.

`Changed`
- CPP
    - `collections`
        - `length` has been renamed to `size` for `sized_t`.
## v0.14.0 - 2026-03-11
`Added`
- C
    - `collections`
        - Added `directory` module.
        - Added `NONE_TYPE` for `file_type_t` enum.
        - Added `file_type_to_string` function.
## v0.13.0 - 2026-02-25
`Added`
- C
    - `collections`
        - Added `files` module.
        - `entry`
            - Added `entry_size` function.
        - `string_builder`
            - Added `string_builder_fit` function.

`Changed`
- C
    - The `entry` module has been moved to `collections`.
    - The `buffer` module has been moved to `collections`
    - `collections`
        - Each creation function for `entry_t` have been marked as non-const.
        - Each removal function for `entry_t` have been marked as non-const.
        - Each function for `entry_t` has been properly error handled, i.e. crash states have been added where applicable.
## v0.12.0 - 2026-02-24
`Added`
- C
    - Added `entry_t` type.
    - Added `file_type_t` enum.
    - `Docs`
        - Added documentation for `entry_t`.

`Changed`
- C
    - `loader_load` no longer depends on a `path_t` to ne passed as an argument. Instead a regular c-string will suffice.The previous behaviour is the same.
## v0.11.0 - 2026-01-30
`Added`
- C
    - Added `library_load` function.
    - Added `library_function` function.
    - Added `library_delete` function.
## v0.10.0 - 2026-01-08
`Added`
- C
    - Added `path` module.
- CPP
    - Added `path` module.
    - `Exceptions`
        - `IOError` has been added.
## v0.9.0 - 2026-01-08
`Added`
- C
    - Added `buffer` module.
    - `Docs`
        - Added `buffer` documentation.
## v0.8.0 - 2026-01-06
`Added`
- CPP
    - Added the `dynamic array` module.
    - `Array`
        - Added the `length` method.
        - Added the `is_empty` method.
    - `Docs`
        - Added the `dynamic array` documentation.

`Changed`
- CPP
    - `Array`
        - All the private member variables are now protected due to implementation changes.
## v0.7.0 - 2026-01-06
`Added`
- CPP
    - Added the `sized` interface.
    - `Docs`
        - Added the `sized` documentation.
## v0.6.0 - 2026-01-03
`Added`
- C
    - Added the `string builder` module.
    - `Docs`
        - Added `string builder` documentation.
## v0.5.0 - 2026-01-02
`Added`
- CPP
    - Added the `array` module.
    - Added the `collection` module.
    - An `AllocationError` has been added.
    - An `IndexError` has been added.
    - An `OutOfRangeError` has been added.
    - `Docs`
        - Added the `array` module documentation.
        - Added the `collection` module documentation.
## v0.4.0 - 2025-12-23
`Added`
- C
    - Added the `string view` module.
    - `Docs`
        - Added the `string view` module documentation.

## v0.3.0 - 2025-12-14
`Added`
- C
    - Added the `flag` module.
    - `Docs`
        - Added `flag` module documentation.

`Changed`
- CPP
    - `ValueError`, `FileNotFoundError`, and `UnreachableError` have been moved to a seperate file: `exceptions.hpp`.
    - `Version`
        - `to_string` now returns a `std::string`.

## v0.2.0 - 2025-12-09
`Added`
- C
    - Added the `logger` module.
    - `Docs`
        - Added the `logger` module documentation.
- CPP
    - Added the `logger` module.
    - `Exception`
        - `UnreachableError` has been added.
        - `FileNotFoundError` has been added.
    - `Docs`
        - Added the `logger` module documentation.

`Changed`
- C
    - `version_init` has been renamed to `version_new` to more closely fit with this package's nomenclature.

## v0.1.0 - 2025-12-06
`Added`
- C
    - Added the `version` module.
    - `Docs`
        - Added documentation for the `version` module.
- CPP
    - Added the `exception` module.
    - Added the `version` module.
    - `Docs`
        - Added documentation for the `version` module.
        - Added documentation for the `exception` module.