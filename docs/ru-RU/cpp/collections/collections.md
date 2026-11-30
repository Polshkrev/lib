# Скопления
Серия структур данных, стандартизирующие общие операции, связанные с соответствующими структурами данных.

## Диаграммы
```mermaid
classDiagram
class collection_t~Type~ {
    <<интерфейс>>
    +append(Type &&item)*
    +at(Integer index) const *Type*
    +remove(Integer index)*
}

class view_t~Type~ {
    <<интерфейс>>
    +collect() slice~Type~*
}

class sized_t {
    <<интерфейс>>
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

collection_t <|.. array_t : Реализует
collection_t .. view_t : Связанный

view_t <|.. array_t : Реализует
view_t o.. sized_t : Агрегат

sized_t <|.. array_t : Реализует
sized_t <|.. slice_t : Реализует

array_t <|-- dynamic_array_t : Переймёт

view_t <-- slice_t : Ассоции́рует
```