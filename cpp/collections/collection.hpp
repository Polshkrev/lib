#ifndef COLLECTION_HPP
#define COLLECTION_HPP

#include <cstddef> // std::size_t

#include "sized.hpp" // sized_t

namespace polutils
{
    namespace collections
    {
        /**
         * @brief Interface to standardize a linear collection.
         */
        template <typename Type>
        struct collection_t : public sized_t
        {
            /**
             * @brief Append a given item to a collection.
             * @param item Item to append to the collection.
             */
            virtual void append(Type &&item) = 0;

            /**
             * @brief Obtain a view to an item within the collection at a given index.
             * @param index Index at which an item is located.
             * @returns A view to an item located within the collection at a given index.
             * @retval If the collection is `empty`, a `nullptr` is returned.
             * @retval If the given `index` is `outside` the `bounds` of the collection, a `nullptr` is returned.
             */
            virtual const Type *at(std::size_t index) const noexcept = 0;

            /**
             * @brief Remove an item within the collection at a given index.
             * @param index Index in the collection at which the removeable value is located.
             * @exception If the array is empty, a `ValueError` is thrown.
             * @exception If the given index is greater than the size of the array, an `OutOfRangeError` is thrown.
             * @exception If the array's memory can not be reallocated, an `AllocationError` is thrown.
             */
            virtual void remove(std::size_t index) = 0;

            /**
             * @brief Deallocate the collection.
             */
            virtual ~collection_t(void) noexcept = default;
        };
    }
}

#endif // COLLECTION_HPP