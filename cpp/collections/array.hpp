#ifndef ARRAY_HPP
#define ARRAY_HPP

#include <memory> // std::unique_ptr, std::make_unique

#include "collection.hpp" // collection_t

namespace polutils
{
    namespace collections
    {
        /**
         * @brief Standardization of a linear array.
         */
        template <typename Type>
        struct array_t : public collection_t<Type>
        {
            public:
                /**
                 * @brief Construct a new array with a fixed capacity.
                 * @exception If the array can not be allocated, an `AllocationError` is thrown.
                 */
                array_t(void);

                /**
                 * @brief Construct a new array with a given capacity.
                 * @exception If the array can not be allocated, an `AllocationError` is thrown.
                 */
                array_t(std::size_t capacity);

                /**
                 * @brief Append an item to the array. This method is marked as virtual and can be overridden.
                 * @param item Item to be appended.
                 * @exception If the array is full, a `ValueError` is thrown.
                 */
                virtual void append(Type &&item) override;

                /**
                 * @brief Obtain a mutable pointer to an element at a given index within the array. This method is marked as virtual and can be overridden.
                 * @param index Index at which the element within the array is located.
                 * @returns A `view` to the `element` at the given `index` within the array.
                 * @retval If the array is evaluated to be `empty`, a `nullptr` is returned.
                 * @retval If the given `index` is `outside` of the array `bounds`, a `nullptr` is returned.
                 */
                virtual const Type *at(std::size_t index) const override;

                /**
                 * @brief Remove an element from the array at a given index.
                 * @param index Index at which the element within the array is located.
                 * @exception If the array is empty, a `ValueError` is thrown.
                 * @exception If the given index is outside of the array bounds, an `OutOfRangeError` is thrown.
                 */
                virtual void remove(std::size_t index) override;

                /**
                 * @brief Obtain the size of the collection.
                 * @returns The size of the collection.
                 */
                constexpr std::size_t size(void) const noexcept;

                /**
                 * @brief Determine if the collection is empty.
                 * @returns True if the collection is determined to be empty, else false.
                 */
                constexpr bool is_empty(void) const noexcept;

                /**
                 * @brief Determine if the array is full.
                 * @returns True if the size of the array is greater than or equal to its capacity.
                 */
                constexpr bool is_full(void) const noexcept;

                /**
                 * @brief Deallocate the array.
                 */
                ~array_t(void) noexcept override;
            protected:
                /**
                 * @brief Resize the array by a factor of two.
                 * @exception If the array can not be reallocated, an `AllocationError` is thrown.
                 */
                void _resize(void);

                /**
                 * @brief Resize the array by a given scalar.
                 * @param scalar Scalar value by which to resize the array.
                 * @exception If the array can not be reallocated, an `AllocationError` is thrown.
                 */
                void _resize(std::size_t scalar);

                /**
                 * @brief Delete the array.
                 */
                virtual void _delete(void) noexcept;
            protected:
                /**
                 * @brief Buffer of type generic items.
                 */
                std::unique_ptr<Type []> __items;

                /**
                 * @brief Size of the allocated items.
                 */
                std::size_t __size;

                /**
                 * @brief Full capacity of the buffer.
                 */
                std::size_t __capacity;
        };
    }
}

#endif // ARRAY_HPP

#ifdef ARRAY_IMPLEMENTATION

#include <cstdlib> // std::malloc, std::realloc, std::free

#define EXCEPTIONS_IMPLEMENTATION
#include "../exceptions.hpp" // AllocationError, ValueError, IndexError, OutOfRangeError

#ifndef ARRAY_CAPACITY
    #define ARRAY_CAPACITY 256
#endif // ARRAY_CAPACITY

namespace
{
    /**
     * @brief Determine whether a given index is within a given range.
     * @param index Index to check.
     * @param lower_limit Lowest value the index can contain.
     * @param upper_limit Highest value the index can contain.
     * @returns True if the index is within the given range, else false.
     */
    constexpr bool __check_bounds(std::size_t index, std::size_t lower_limit, std::size_t upper_limit) noexcept
    {
        return (index >= lower_limit && index <= upper_limit);
    }
}

namespace polutils
{
    namespace collections
    {
        /**
         * @brief Construct a new array with a fixed capacity.
         * @exception If the array can not be allocated, an `AllocationError` is thrown.
         */
        template <typename Type>
        array_t<Type>::array_t(void) : array_t<Type>(ARRAY_CAPACITY) {}

        /**
         * @brief Construct a new array with a given capacity.
         * @exception If the array can not be allocated, an `AllocationError` is thrown.
         */
        template <typename Type>
        array_t<Type>::array_t(std::size_t capacity) : __items(nullptr), __size(0), __capacity(capacity)
        {
            if (capacity == 0)
            {
                throw AllocationError("Can not allocate a capacity of zero.");
            }
            try
            {
                __items = std::make_unique<Type []>(capacity);
            }
            catch (const std::bad_alloc &except)
            {
                throw AllocationError("Can not allocate a new array: %s.\n", except.what());
            }
        }

        /**
         * @brief Append an item to the array. This method is marked as virtual and can be overridden.
         * @param item Item to be appended.
         * @exception If the array is full, a `ValueError` is thrown.
         */
        template <typename Type>
        void array_t<Type>::append(Type &&item)
        {
            if (is_full()) throw ValueError("Can not add an element to a full array of size %zu.", __size);
            __items[__size++] = item;
        }

        /**
         * @brief Obtain a mutable pointer to an element at a given index within the array. This method is marked as virtual and can be overridden.
         * @param index Index at which the element within the array is located.
         * @returns A `view` to the `element` at the given `index` within the array.
         * @retval If the array is evaluated to be `empty`, a `nullptr` is returned.
         * @retval If the given `index` is `outside` of the array `bounds`, a `nullptr` is returned.
         */
        template <typename Type>
        const Type *array_t<Type>::at(std::size_t index) const
        {
            if (is_empty()) return nullptr;
            else if (!__check_bounds(index, 0, __size - 1)) return nullptr;
            return &__items[index];
        }

        /**
         * @brief Remove an element from the array at a given index.
         * @param index Index at which the element within the array is located.
         * @exception If the array is empty, a `ValueError` is thrown.
         * @exception If the given index is outside of the array bounds, an `OutOfRangeError` is thrown.
         */
        template <typename Type>
        void array_t<Type>::remove(std::size_t index)
        {
            if (is_empty()) throw ValueError("Can not remove an element from an empty array.");
            else if (index >= __size) throw OutOfRangeError("Can not access element outside of array bounds.");
            for (std::size_t current_index = index; current_index + 1 < __size; ++current_index)
            {
                __items[current_index] = __items[current_index + 1];
            }
            __size--;
        }

        /**
         * @brief Obtain the size of the collection.
         * @returns The size of the collection.
         */
        template <typename Type>
        constexpr std::size_t array_t<Type>::size(void) const noexcept
        {
            return __size;
        }

        /**
         * @brief Determine if the collection is empty.
         * @returns True if the collection is determined to be empty, else false.
         */
        template <typename Type>
        constexpr bool array_t<Type>::is_empty(void) const noexcept
        {
            return __size == 0 || nullptr == __items;
        }

        /**
         * @brief Determine if the array is full.
         * @returns True if the size of the array is greater than or equal to its capacity.
         */
        template <typename Type>
        constexpr bool array_t<Type>::is_full(void) const noexcept
        {
            return __size >= __capacity;
        }

        /**
         * @brief Resize the array by a factor of two.
         * @exception If the array can not be reallocated, an `AllocationError` is thrown.
         */
        template <typename Type>
        void array_t<Type>::_resize(void)
        {
            _resize(2);
        }

        /**
         * @brief Resize the array by a given scalar.
         * @param scalar Scalar value by which to resize the array.
         * @exception If the array can not be reallocated, an `AllocationError` is thrown.
         */
        template <typename Type>
        void array_t<Type>::_resize(std::size_t scalar)
        {
            if (scalar < 2) return;
            std::size_t new_capacity = __capacity * scalar;
            std::unique_ptr<Type []> resized_items = std::make_unique<Type []>(new_capacity);
            for (std::size_t index = 0; index < __size; ++index)
            {
                resized_items[index] = std::move(__items[index]);
            }
            __items = std::move(resized_items);
            __capacity = new_capacity;
        }

        /**
         * @brief Delete the array.
         */
        template <typename Type>
        void array_t<Type>::_delete(void) noexcept
        {
            __items.reset();
            __capacity = 0;
            __size = 0;
        }

        /**
         * @brief Deallocate the array.
         */
        template <typename Type>
        array_t<Type>::~array_t(void) noexcept
        {
            _delete();
        }
    }
}

#endif // ARRAY_IMPLEMENTATION