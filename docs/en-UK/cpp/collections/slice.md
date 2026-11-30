# Slice
Implementation of a `non-owning`, `read-only` view of a `contiguous` memory region.
## Table Of Contents
1.  [Construction](#construction)
2.  [Access](#access)
3.  [Implements](#implements)
### Construction
To construct a slice, there are two available constructors. The default constructor creates an empty slice, whereas the parameterized constructor takes a `pointer` to an `existing` array and its size.
Since a slice is `non-owning`, it does `not` `allocate`, `deallocate`, or `manage` the `lifetime` of the underlying memory. The supplied memory `must` remain `valid` for the `lifetime` of the `slice`.
### Access
To access an item within the slice, there are two available methods: `operator[]` and `at`.
The `operator[]` method takes an `index` and returns a `constant reference` to the item stored at the given index. This method does `not` perform `bounds checking`, meaning that accessing an index outside the bounds of the slice results in `undefined behaviour`.
The `at` method provides `bounds-checked` access. It takes in an index and returns a constant reference to the item stored at the given index. If the given index is `greater than or equal to` the `size` of the slice, an `IndexError` is thrown.
### Implements
This structure implements the
[Sized](/docs/en-UK/cpp/collections/sized.md) interface.
