#ifndef VIEW_HPP
#define VIEW_HPP

#include "slice.hpp" // polutils::collections::slice_t

namespace polutils
{
    namespace collections
    {
        template <typename Type>
        struct view_t : public sized_t
        {
            /**
             * @brief Obtain a slice of the underlying data of a collection.
             * @returns A slice of the underlying data of a collection.
             */
            virtual slice_t<Type> collect(void) const noexcept = 0;

            /**
             * @brief Deallocate a view.
             */
            virtual ~view_t(void) = default;
        };
    }
    
}

#endif // VIEW_HPP