# Ошибка
Обертка для `std::exception`, основанная на [ошибках Python](https://docs.python.org/3/tutorial/errors.html).
Она будет использоваться в качестве базового класса для более простого определения пользовательских исключений.
## Оглавление
1. [Использование](#использование)
2. [Иерархия](#иерархия)
## Использование
Чтобы использовать базовый класс без создания подкласса, можно использовать конструктор по умолчанию или конструктор, использующий строковое представление сообщения. Доступна перегрузка `operator<<`. Для создания подкласса необходимо вызвать защищённый метод `_assign_name` в конструкторе подкласса. Я решил передавать сообщение подкласса базовому классу в «списке инициализатора класса». Вот пример банковского проекта:
```cpp
#include <string>
#include <exception.hpp>

InsufficientFundsError::InsufficientFundsError(const std::string &message) : Exception(message.data())
{
    _assign_name("InsufficientFundsError");
}
```
## Иерархия
```mermaid
classDiagram
class Exception {
    -String __name
    -String __message
    -String __repr
    #_asign_name(String name)
    #_asign_repr()
    +to_string() C-String
    +what() C-String
}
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
class NotImplementedError {}

Exception <|-- AllocationError
Exception <|-- ValueError
Exception <|-- IndexError
Exception <|-- UnreachableError
Exception <|-- FileNotFoundError
Exception <|-- FileExistsError
Exception <|-- IOError
Exception <|-- NotImplementedError

ValueError <|-- UnderflowError
ValueError <|-- OverflowError

IndexError <|-- OutOfRangeError
```