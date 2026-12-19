#ifndef DIRECTORY_HPP_
#define DIRECTORY_HPP_

#include "doc.hpp" // ! NEEDED FOR NAMESPACE DOCUMENTATION

#include <memory> // std::unique_ptr, std::make_unique

#include "../collections/collection.hpp" // collections::collection_t
#include "../collections/slice.hpp" // collections::slice_t

#include "entry.hpp" // entry_t

namespace polutils
{
    namespace fayl
    {
        /**
         * @brief Representation of a `directory` on the file system.
         */
        struct directory_t : public collections::collection_t<entry_t>
        {
            /**
             * @brief `Construct` a directory type of the `current` working directory.
             * @exception If the internal `entry_t` array can not be `allocated`, an `AllocationError` is thrown.
             */
            explicit directory_t(void);

            /**
             * @brief `Construct` a directory of a given `root`.
             * @param root Root of the directory.
             * @exception If the internal `entry_t` array can not be `allocated`, an `AllocationError` is thrown.
             */
            explicit directory_t(path_t &&root);

            /**
             * @brief `Construct` a directory of a given `initial` capacity.
             * @param capacity Initial allocation capacity of the internal `entry_t` array.
             * @exception If the internal `entry_t` array can not be allocated, an `AllocationError` is thrown.
             */
            explicit directory_t(std::size_t capacity);

            /**
             * @brief `Append` a given `entry_t` item to the directory.
             * @param item Item to append to the directory.
             * @exception If the `internal` array can `not` be reallocated, an `AllocationError` is thrown.
             */
            void append(entry_t &&item) override;

            /**
             * @brief `Fill` the directory with the `entries` contained at its `root`.
             * @returns `True` if the entries contained at the root `can` be obtained, else `false`.
             */
            bool fill(void);

            /**
             * @brief Obtain a `pointer` to the `entry_t` stored at the given index.
             * @param index Index at which the entry is stored.
             * @returns A `pointer` to the `entry` at the given `index`.
             * @retval If the given `index` is `greater` than or `equal` to the `size` of the directory, a `nullptr` is returned.
             */
            const entry_t *at(std::size_t index) const noexcept override;

            /**
             * @brief Remove the entry stored at the given index.
             * @param index Index at which the entry is stored.
             * @exception If the directory is empty, an `IndexError` is thrown.
             * @exception If the given index is greater than or equal to the size of the directory, an `IndexError` is thrown.
             */
            void remove(std::size_t index) override;

            /**
             * @brief Obtain a `slice` of the underlying data of the `directory`.
             * @returns A `slice` of the underlying data of a `directory`.
             */
            polutils::collections::slice_t<entry_t> collect(void) const noexcept;

            /**
             * @brief Obtain the `root` of the `directory`.
             * @returns The `root` of the `directory`.
             */
            constexpr const path_t &root(void) const noexcept;

            /**
             * @brief Obtain the `size` of the `directory`.
             * @returns The `size` of the `directory`.
             */
            constexpr std::size_t size(void) const noexcept override;

            /**
             * @brief Determine if the `directory` is `empty`.
             * @returns `True` if the directory's `size` is `zero`, else `false`.
             */
            constexpr bool is_empty(void) const noexcept override;

            /**
             * @brief Determine if the `directory` is `full`.
             * @returns `True` if the directory's `size` is `greater` than or `equal` to its `capacity`.
             */
            constexpr bool is_full(void) const noexcept override;
            protected:
                /**
                 * @brief Resize the directory's internal `entry_t` array by a factor of two.
                 * @exception If the `capacity` is `greater` than the `maximum` allowed by `type`, an `OverflowError` is thrown.
                 * @exception If the `internal` array can not be `reallocated`, an `AllocationError` is thrown.
                 */
                void _resize(void);

                /**
                 * @brief `Resize` the directory's internal `entry_t` array by a given `scaler`.
                 * @param scaler The `scaler` value by which to `exponentially` increase the `capacity` of the directory's `internal` array.
                 * @exception If the `capacity` is `greater` than the `maximum` allowed by `type`, an `OverflowError` is thrown.
                 * @exception If the `internal` array can not be `reallocated`, an `AllocationError` is thrown.
                 */
                void _resize(std::size_t scaler);
            private:
                /**
                 * @brief `Construct` a directory of a given root and `initial` capacity.
                 * @param root Root of the directory.
                 * @param capacity Initial `allocation` capacity of the internal `entry_t` array.
                 * @exception If the internal `entry_t` array can not be `allocated`, an `AllocationError` is thrown.
                 */
                directory_t(path_t &&root, std::size_t capacity);

                /**
                 * @brief Root of the directory.
                 */
                path_t __root;

                /**
                 * @brief Size of the directory.
                 */
                std::size_t __size;

                /**
                 * @brief Capacity of the directory.
                 */
                std::size_t __capacity;

                /**
                 * @brief Internal owned array of entries.
                 */
                std::unique_ptr<entry_t[]> __entries;
        };
    }
}

#endif // DIRECTORY_HPP_

#ifdef DIRECTORY_IMPLEMENTATION

#include <cstddef> // std::size_t
#include <cstdint> // SIZE_MAX
#include <cstring> // std::strcmp
#include <cwchar> // std::wcscmp

#include <optional> // std::optional, std::nullopt
#include <string> // std::string, std::wstring
#include <string_view> // std::string_view, std::wstring_view

#include <new> // std::bad_alloc
#include <utility> // std::move

#ifdef _WIN32
    #include <minwindef.h> // HANDLE
    #include <handleapi.h> // INVALID_HANDLE_VALUE, FindClose
    #include <fileapi.h> // FindFirstFileW, FindNextFileW, WIN32_FIND_DATA, FILE_ATTRIBUTE_DIRECTORY
    #include <errhandlingapi.h> // GetLastError
    #include <stringapiset.h> // MultiByteToWideChar
    #include <winnls.h> // CP_UTF8, MB_ERR_INVALID_CHARS
#elif defined(__linux__)
    #include <dirent.h> // DIR, opendir, readdir, closedir
    #include <sys/stat.h> // stat, struct stat, S_ISDIR
#endif // _WIN32

namespace
{
    /**
     * @brief Initial directory capacity.
     */
    #define DIRECTORY_CAPACITY 256

#ifdef _WIN32
    /**
     * @brief Convert a given `UTF-8` string to a `UTF-16` string.
     * @param string UTF-8 string to convert.
     * @returns A converted `UTF-16` string.
     * @retval If the given `string` can `not` be converted, a `std::nullopt` is returned.
     */
    static std::optional<std::wstring> __utf8_to_utf16(std::string_view string)
    {
        int size = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, string.data(), -1, nullptr, 0);
        if (size <= 0) return std::nullopt;
        std::wstring result(static_cast<std::size_t>(size), L'\0');
        if (MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, string.data(), -1, &result[0], size) <= 0) return std::nullopt;
        result.resize(result.size() - 1);
        return result;
    }

    /**
     * @brief Convert a given `UTF-16` string to a `UTF-8` string.
     * @param source UTF-16 string to convert.
     * @param destination UTF-8 string to `set` to the `result` of the conversion.
     * @returns `True` if the given string is able to be `converted`, else `false`.
     */
    static bool __utf16_to_utf8(std::wstring_view source, std::string &destination)
    {
        int size = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, source.data(), static_cast<int>(source.size()), nullptr, 0, nullptr, nullptr);
        if (size <= 0) return false;
        destination.resize(static_cast<std::size_t>(size));
        return WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, source.data(), static_cast<int>(source.size()), destination.data(), size, nullptr, nullptr) == size;
    }

    /**
     * @brief Fill a directory with the `entries` contained at the given `path`.
     * @param directory Directory to which `entries` are appended.
     * @param path Directory path from which to `obtain` entries.
     * @returns `True` if the entries contained at the given path `can` be obtained, else `false`.
     */
    static bool __fill(polutils::fayl::directory_t *directory, const std::wstring &path)
    {
        std::wstring search_path = path + L"\\*";
        WIN32_FIND_DATAW data;
        HANDLE find_handle = FindFirstFileW(search_path.c_str(), &data);
        if (INVALID_HANDLE_VALUE == find_handle) return false;
        do
        {
            if (std::wcscmp(data.cFileName, L".") == 0 || std::wcscmp(data.cFileName, L"..") == 0) continue;
            std::wstring wide_entry_path = path + L"\\" + data.cFileName;
            std::string entry_string;
            bool result = __utf16_to_utf8(wide_entry_path, entry_string);
            if (!result)
            {
                FindClose(find_handle);
                return false;
            }
            polutils::fayl::path_t entry_path(entry_string);
            if (data.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
            {
                directory->append(polutils::fayl::entry_t(entry_path, polutils::fayl::type_t::DIRECTORY));
                if (!__fill(directory, wide_entry_path))
                {
                    FindClose(find_handle);
                    return false;
                }
            }
            else directory->append(polutils::fayl::entry_t(entry_path, polutils::fayl::type_t::FILE));
        } while(FindNextFileW(find_handle, &data) != 0);
        DWORD error = GetLastError();
        if (!FindClose(find_handle)) return false;
        return error == ERROR_NO_MORE_FILES;
    }
#elif defined(__linux__)
    /**
     * @brief Fill a directory with the `entries` contained at the given `path`.
     * @param directory Directory to which `entries` are appended.
     * @param path Directory path from which to `obtain` entries.
     * @returns `True` if the entries contained at the given path `can` be obtained, else `false`.
     */
    static bool __fill(polutils::fayl::directory_t *directory, const polutils::fayl::path_t &path)
    {
        DIR *directory_handle = opendir(path.to_string());
        if (nullptr == directory_handle) return false;
        struct dirent *dir_entry = NULL;
        while (nullptr != (dir_entry = readdir(directory_handle)))
        {
            if (std::strcmp(dir_entry->d_name, ".") == 0 || std::strcmp(dir_entry->d_name, "..") == 0) continue;
            path_t entry_path = path / dir_entry->d_name;
            struct stat information;
            if (stat(entry_path.to_string().c_str(), &information) != 0)
            {
                closedir(directory_handle);
                return false;
            }
            else if (dir_entry->d_type == DT_DIR)
            {
                directory->append(polutils::fayl::entry_t(entry_path, polutils::fayl::type_t::DIRECTORY));
                if (!__fill(directory, entry_path))
                {
                    closedir(directory_handle);
                    return false;
                }
            }
            else if (dir_entry->d_type == DT_UNKNOWN) directory->append(polutils::fayl::entry_t(entry_path, polutils::fayl::type_t::NONE));
            else directory->append(polutils::fayl::entry_t(entry_path, polutils::fayl::type_t::FILE));
        }
        closedir(directory_handle);
        return true;
    }
#endif // _WIN32
}

namespace polutils
{
    namespace fayl
    {
        /**
         * @brief `Construct` a directory type of the `current` working directory.
         * @exception If the internal `entry_t` array can not be `allocated`, an `AllocationError` is thrown.
         */
        directory_t::directory_t(void) : directory_t(path_t(), DIRECTORY_CAPACITY) {}

        /**
         * @brief `Construct` a directory of a given `root`.
         * @param root Root of the directory.
         * @exception If the internal `entry_t` array can not be `allocated`, an `AllocationError` is thrown.
         */
        directory_t::directory_t(path_t &&root) : directory_t(std::move(root), DIRECTORY_CAPACITY) {}

        /**
         * @brief `Construct` a directory of a given `initial` capacity.
         * @param capacity Initial allocation capacity of the internal `entry_t` array.
         * @exception If the internal `entry_t` array can not be allocated, an `AllocationError` is thrown.
         */
        directory_t::directory_t(std::size_t capacity) : directory_t(path_t(), capacity) {}

        /**
         * @brief `Construct` a directory of a given root and `initial` capacity.
         * @param root Root of the directory.
         * @param capacity Initial `allocation` capacity of the internal `entry_t` array.
         * @exception If the internal `entry_t` array can not be `allocated`, an `AllocationError` is thrown.
         */
        directory_t::directory_t(path_t &&root, std::size_t capacity) : __root(root), __size(0), __capacity(capacity), __entries(nullptr)
        {
            if (__capacity == 0) throw AllocationError("Can not allocate a capacity of zero.");
            try
            {
                __entries = std::make_unique<entry_t []>(capacity);
            }
            catch (const std::bad_alloc &except)
            {
                throw AllocationError("Can not allocate a new array: %s.\n", except.what());
            }
        }

        /**
         * @brief `Append` a given `entry_t` item to the directory.
         * @param item Item to append to the directory.
         * @exception If the `internal` array can `not` be reallocated, an `AllocationError` is thrown.
         */
        void directory_t::append(entry_t &&item)
        {
            if (is_full())
            {
                _resize();
            }
            __entries[__size++] = std::move(item);
        }

        /**
         * @brief `Fill` the directory with the `entries` contained at its `root`.
         * @returns `True` if the entries contained at the root `can` be obtained, else `false`.
         */
        bool directory_t::fill(void)
        {
#ifdef _WIN32
            std::optional<std::wstring> wide_path = __utf8_to_utf16(__root.to_string());
            if (!wide_path) return false;
            return __fill(this, wide_path.value());
#elif defined(__linux__)
            return __fill(this, __root.to_string());
#endif // _WIN32
        }

        /**
         * @brief Obtain a `pointer` to the `entry_t` stored at the given index.
         * @param index Index at which the entry is stored.
         * @returns A `pointer` to the `entry` at the given `index`.
         * @retval If the given `index` is `greater` than or `equal` to the `size` of the directory, a `nullptr` is returned.
         */
        const entry_t *directory_t::at(std::size_t index) const noexcept
        {
            if (index >= size()) return nullptr;
            return &__entries[index];
        }

        /**
         * @brief Obtain a `slice` of the underlying data of the `directory`.
         * @returns A `slice` of the underlying data of a `directory`.
         */
        polutils::collections::slice_t<entry_t> directory_t::collect(void) const noexcept
        {
            return polutils::collections::slice_t<entry_t>(__entries.get(), __size);
        }

        /**
         * @brief Obtain the `root` of the `directory`.
         * @returns The `root` of the `directory`.
         */
        constexpr const path_t &directory_t::root(void) const noexcept
        {
            return __root;
        }

        /**
         * @brief Obtain the `size` of the `directory`.
         * @returns The `size` of the `directory`.
         */
        constexpr std::size_t directory_t::size(void) const noexcept
        {
            return __size;
        }

        /**
         * @brief Determine if the `directory` is `empty`.
         * @returns `True` if the directory's `size` is `zero`, else `false`.
         */
        constexpr bool directory_t::is_empty(void) const noexcept
        {
            return __size == 0;
        }

        /**
         * @brief Determine if the `directory` is `full`.
         * @returns `True` if the directory's `size` is `greater` than or `equal` to its `capacity`.
         */
        constexpr bool directory_t::is_full(void) const noexcept
        {
            return __size >= __capacity;
        }

        /**
         * @brief `Remove` the entry stored at the given `index`.
         * @param index Index at which the `entry` is stored.
         * @exception If the directory is `empty`, an `IndexError` is thrown.
         * @exception If the given `index` is `greater` than or `equal` to the `size` of the directory, an `IndexError` is thrown.
         */
        void directory_t::remove(std::size_t index)
        {
            if (is_empty())
            {
                throw IndexError("Can not remove from an empty directory.");
            }
            else if (index >= size())
            {
                throw IndexError("Can not remove from directory of size %zu at index %zu.", size(), index);
            }
            for (std::size_t current = index; current < __size - 1; ++current)
            {
                __entries[current] = std::move(__entries[current + 1]);
            }
            __size--;
        }

        /**
         * @brief Resize the directory's internal `entry_t` array by a factor of two.
         * @exception If the `capacity` is `greater` than the `maximum` allowed by `type`, an `OverflowError` is thrown.
         * @exception If the `internal` array can not be `reallocated`, an `AllocationError` is thrown.
         */
        void directory_t::_resize(void)
        {
            _resize(2);
        }

        /**
         * @brief `Resize` the directory's internal `entry_t` array by a given `scaler`.
         * @param scaler The `scaler` value by which to `exponentially` increase the `capacity` of the directory's `internal` array.
         * @exception If the `capacity` is `greater` than the `maximum` allowed by `type`, an `OverflowError` is thrown.
         * @exception If the `internal` array can not be `reallocated`, an `AllocationError` is thrown.
         */
        void directory_t::_resize(std::size_t scaler)
        {
            if (scaler < 2) return;
            else if (__capacity > (SIZE_MAX / scaler)) throw OverflowError("The capacity has overflown its type.");
            std::size_t new_capacity = __capacity * scaler;
            if (new_capacity > (SIZE_MAX / sizeof(entry_t))) throw OverflowError("The directory allocation size has overflown its type.");
            std::unique_ptr<entry_t []> resized_items = std::make_unique<entry_t []>(new_capacity);
            for (std::size_t index = 0; index < __size; ++index)
            {
                resized_items[index] = std::move(__entries[index]);
            }
            __entries = std::move(resized_items);
            __capacity = new_capacity;
        }
    }
}
#endif // DIRECTORY_IMPLEMENTATION