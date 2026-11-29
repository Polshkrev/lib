#ifndef SLICE_HPP
#define SLICE_HPP

#include "sized.hpp" // sized_t

namespace polutils
{
    namespace collections
    {
        /**
         * @brief Representation of a non-owning read-only contiguous memory region.
         */
        template <typename Type>
        struct slice_t : public sized_t
        {
            public:
                /**
                 * @brief Construct an empty slice.
                 */
                explicit slice_t(void) noexcept;

                /**
                 * @brief Construct a slice from an existing array.
                 * @param data View to the data to iterate.
                 * @param count Size of the data to iterate.
                 */
                explicit slice_t(const Type *data, std::size_t count) noexcept;

                /**
                 * @brief Access an element at the given `index`.
                 * @param index Index at which to `access` the element within the slice.
                 * @returns A `view` to the element at the given `index` within the array.
                 */
                constexpr const Type &operator[](std::size_t index) const noexcept;

                /**
                 * @brief Access an element at the given index.
                 * @param index Index at which to access the element within the slice.
                 * @returns A view to the element at the given index within the array.
                 * @exception If the index is `greater` than or `equal` to the `size` of the array, an `IndexError` is thrown.
                 */
                const Type &at(std::size_t index) const;

                /**
                 * @brief Obtain the number of elements within a slice.
                 * @returns The size of the slice.
                 */
                constexpr std::size_t size(void) const noexcept override;

                /**
                 * @brief Determine whether the slice is empty.
                 * @returns `True` if the size of the slice is `equal` to the `zero`, else `false`.
                 */
                constexpr bool is_empty(void) const noexcept override;

                /**
                 * @brief Determine whether the slice is full.
                 * @returns `True` if the size of the slice is `equal` to the `numeric` size `limit`, else `false`.
                 */
                constexpr bool is_full(void) const noexcept override;
            private:
                /**
                 * @brief Iterator over the stored slice data.
                 */
                const Type *__items;
                /**
                 * @brief Size of the iterator.
                 */
                std::size_t __size;
        };
    }
}

#endif // SLICE_HPP

#ifdef SLICE_IMPLEMENTATION

#include <limits> // std::numeric_limits<std::size_t>::max

#include "../exceptions.hpp" // IndexError

namespace polutils
{
    namespace collections
    {
            /**
             * @brief Construct an empty slice.
             */
            template <typename Type>
            slice_t<Type>::slice_t(void) noexcept : __items(nullptr), __size(0) {}

            /**
             * @brief Construct a slice from an existing array.
             * @param data View to the data to iterate.
             * @param count Size of the data to iterate.
             */
            template <typename Type>
            slice_t<Type>::slice_t(const Type *data, std::size_t count) noexcept : __items(data), __size(count) {}

            /**
             * @brief Access an element at the given `index`.
             * @param index Index at which to `access` the element within the slice.
             * @returns A `view` to the element at the given `index` within the array.
             */
            template <typename Type>
            constexpr const Type &slice_t<Type>::operator[](std::size_t index) const noexcept
            {
                return __items[index];
            }

            /**
             * @brief Access an element at the given index.
             * @param index Index at which to access the element within the slice.
             * @returns A view to the element at the given index within the array.
             * @exception If the index is `greater` than or `equal` to the `size` of the array, an `IndexError` is thrown.
             */
            template <typename Type>
            const Type &slice_t<Type>::at(std::size_t index) const
            {
                if (index >= __size) throw IndexError("Can not access slice of size '%zu' at index '%zu'.", __size, index);
                return __items[index];
            }

            /**
             * @brief Obtain the number of elements within a slice.
             * @returns The size of the slice.
             */
            template <typename Type>
            constexpr std::size_t slice_t<Type>::size(void) const noexcept
            {
                return __size;
            }

            /**
             * @brief Determine whether the slice is empty.
             * @returns `True` if the size of the slice is `equal` to the `zero`, else `false`.
             */
            template <typename Type>
            constexpr bool slice_t<Type>::is_empty(void) const noexcept
            {
                return __size == 0;
            }

            /**
             * @brief Determine whether the slice is full.
             * @returns `True` if the size of the slice is `equal` to the `numeric` size `limit`, else `false`.
             */
            template <typename Type>
            constexpr bool slice_t<Type>::is_full(void) const noexcept
            {
                return __size == std::numeric_limits<std::size_t>::max();
            }
    }
}
#endif // SLICE_IMPLEMENTATION