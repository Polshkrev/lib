# Collections
A series of data structures that standardize the common operation associated with the respective data structures.

## Diagrams
```mermaid
classDiagram
class collection_t~Type~ {
    <<interface>>
    +append(Type &&item)*
    +at(Integer index) const *Type*
    +remove(Integer index)*
}

class view_t~Type~ {
    <<interface>>
    +collect() slice~Type~*
}

class sized_t {
    <<interface>>
    +size() Integer*
    +is_empty() bool*
    +is_full() bool*
}

class slice_t~Type~ {
    -const Type *__items
    -Integer __size
    +operator[](Integer index) const &Type
    +at(Integer index) const *Type
    +size() Integer
    +is_empty() bool
    +is_full() bool
}

class array_t~Type~ {
    -Integer __size
    -Integer __capcity
    -Type *__items
    +append(Type &&item)
    +at(Integer index) const *Type
    +remove(Integer index)
    +collect() slice_t~Type~
    +size() Integer
    +is_empty() bool
    +is_full() bool
    #_resize()
    #_resize(Integer scalar)
}

class dynamic_array_t~Type~ {
    +append(Type &&item)
}

collection_t <|.. array_t : Implements
collection_t .. view_t : Linked

view_t <|.. array_t : Implements
view_t o.. sized_t : Aggregates

sized_t <|.. array_t : Implements
sized_t <|.. slice_t : Implements

array_t <|-- dynamic_array_t : Inherits

view_t <-- slice_t : Associates
```