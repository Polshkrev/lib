#ifndef DIRECTORY_H
#define DIRECTORY_H

#if defined(__cplusplus)
extern "C" {
#endif

#define ENTRY_IMPLEMENTATION
#include "entry.h" // entry_t

#include <stdbool.h> // bool

/**
 * @brief Representation of a directory on the filesystem.
 */
typedef struct
{
    size_t size;
    size_t capacity;
    path_t root;
    entry_t *entries;
} directory_t;

/**
 * @brief Construct a new directory at a given root.
 * @param root Root of the directory.
 * @returns A directory at the given root.
 * @exception If the underlying entry array can not be allocated, an `AllocationError` is printed to standard error and the programme exits.
 */
directory_t directory_init(path_t root);

/**
 * @brief Construct a new directory at a given root with a given initial capacity.
 * @param root Root of the directory.
 * @param capacity Initial capacity of the directory.
 * @returns A directory at the given root with the given capacity.
 * @exception If the underlying entry array can not be allocated, an `AllocationError` is printed to standard error and the programme exits.
 */
directory_t directory_init_with_capacity(path_t root, size_t capacity);

/**
 * @brief Append an entry to the directory.
 * @param directory Directory to which to append.
 * @param entry Entry from which to append.
 * @exception If the directory can not be reallocated, an `AllocationError` is printed to standard error and the programme exits.
 */
void directory_append(directory_t *directory, entry_t entry);

/**
 * @brief Fill a directory with its filesystem entries.
 * @param directory Directory to populate.
 * @returns True if the entries can be obtained, otherwise false.
 */
bool directory_fill(directory_t *directory);

/**
 * @brief Obtain a pointer to an entry at a given index.
 * @param directory Directory from which to access.
 * @param index Index at which the directory is to be accessed.
 * @exception If the index is outside of the bounds of the directory, an `IndexError` is printed to standard error and the programme exits.
 */
entry_t *directory_at(directory_t *directory, size_t index);

/**
 * @brief Resize a given directory by a factor of two.
 * @param directory Directory to resize.
 * @exception If the directory can not be reallocated, an `AllocationError` is printed to standard error and the programme exits.
 */
void directory_resize(directory_t *directory);

/**
 * @brief Resize a given directory by an exponential factor.
 * @param directory Directory to resize.
 * @param scaler Exponential scaler by which to resize the directory. Values less than `2` cause no operation.
 * @exception If the resulting capacity would overflow `size_t`, an `OverflowError` is printed to `stderr` and the programme exits after the given directory is deallocated.
 * @exception If the directory can not be reallocated, an `AllocationError` is printed to `stderr` and the programme exits after the given directory is deallocated.
 */
void directory_resize_by(directory_t *directory, size_t scaler);

/**
 * @brief Remove from a given directory at a given index.
 * @param directory Directory from which to remove.
 * @param index Index at which to remove an entry.
 * @exception If the given index is outside of the bounds of the directory, an `IndexError` is printed to standard error and the programme exits.
 */
void directory_remove(directory_t *directory, size_t index);

/**
 * @brief Determine if the given directory is empty.
 * @param directory Directory to evaluate.
 * @returns True if the given directory is evaluated to be empty, else false.
 */
bool directory_empty(const directory_t *directory);

/**
 * @brief Deallocate a directory.
 * @param directory Directory to deallocate.
 */
void directory_delete(directory_t *directory);

#if defined(__cplusplus)
}
#endif

#endif // DIRECTORY_H

#ifdef DIRECTORY_IMPLEMENTATION

#if defined(__cplusplus)
extern "C" {
#endif

#include <stdio.h> // fprintf, stderr
#include <stdlib.h> // malloc, realloc, free, exit, NULL

#ifndef DIRECTORY_CAPACITY
/**
 * @brief Initial directory capacity.
 */
#define DIRECTORY_CAPACITY 256
#endif // DIRECTORY_CAPACITY

#ifdef _WIN32

#include <windows.h>
#include <strsafe.h>
#include <wchar.h>

/**
 * @brief Construct a child path from a parent path and filename.
 * @param destination Buffer receiving the resulting path.
 * @param capacity Capacity of the destination buffer.
 * @param parent Parent directory path.
 * @param filename Child filename.
 * @returns True if the path two given paths can be joined, else false.
 */
static bool __join_path_windows(wchar_t *destination, size_t capacity, const wchar_t *parent, const wchar_t *filename)
{
    if (NULL == destination || NULL == parent || NULL == filename || 0 == capacity) return false;
    return SUCCEEDED(StringCchPrintfW(destination, capacity, L"%ls\\%ls", parent, filename));
}

/**
 * @brief Convert a UTF-8 string to a UTF-16 string.
 * @param destination Buffer receiving the UTF-16 string.
 * @param capacity Capacity of the destination buffer.
 * @param source UTF-8 string to convert.
 * @returns True if conversion succeeds, otherwise false.
 */
static bool __utf8_to_utf16(wchar_t *destination, size_t capacity, const char *source)
{
    if (capacity > INT_MAX) return false;
    int result = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, source, -1, destination, (int)capacity);
    return result > 0;
}

/**
 * @brief Convert a UTF-16 string to a UTF-8 string.
 * @param destination Buffer receiving the UTF-8 string.
 * @param capacity Capacity of the destination buffer.
 * @param source UTF-16 string.
 * @returns True if conversion succeeds, otherwise false.
 */
static bool __utf16_to_utf8(char *destination, size_t capacity, const wchar_t *source)
{
    if (capacity > INT_MAX) return false;
    int result = WideCharToMultiByte(CP_UTF8, WC_ERR_INVALID_CHARS, source, -1, destination, (int)capacity, NULL, NULL);
    return result > 0;
}

/**
 * @brief Obtain the files contained at the given directory path.
 * @param files Array of files to which to append.
 * @param path Directory path from which to obtain files.
 * @returns True if the files contained at the given path can be obtained, else false.
 */
static bool __get_entries_windows(directory_t *directory, const wchar_t *path)
{
    wchar_t search_path[PATH_MAXIMUM + 2];
    if (!__join_path_windows(search_path, sizeof(search_path) / sizeof(search_path[0]), path, L"*")) return false;
    WIN32_FIND_DATAW information;
    HANDLE find = FindFirstFileW(search_path, &information);
    if (INVALID_HANDLE_VALUE == find) return false;
    bool success = true;
    do
    {
        if (wcscmp(information.cFileName, L".") == 0 || wcscmp(information.cFileName, L"..") == 0) continue;
        wchar_t full_path[PATH_MAXIMUM + 1];
        if (!__join_path_windows(full_path, sizeof(full_path) / sizeof(full_path[0]), path, information.cFileName))
        {
            success = false;
            break;
        }
        char entry_string[PATH_MAXIMUM + 1];
        if (!__utf16_to_utf8(entry_string, sizeof(entry_string), full_path))
        {
            success = false;
            break;
        }
        path_t entry_path = path_from(entry_string);
        entry_t entry = entry_init(entry_path);
        if (information.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
        {
            entry.type = DIRECTORY_ENTRY_TYPE;
            directory_append(directory, entry);
            if (information.dwFileAttributes & FILE_ATTRIBUTE_REPARSE_POINT) continue;
            else if (!__get_entries_windows(directory, full_path))
            {
                success = false;
                break;
            }
        }
        else
        {
            entry.type = FILE_ENTRY_TYPE;
            directory_append(directory, entry);
        }
    } while (FindNextFileW(find, &information));
    if (success && (GetLastError() != ERROR_NO_MORE_FILES || !FindClose(find))) success = false;
    return success;
}
#else
/**
 * @brief Obtain the files contained at the given directory path.
 * @param files Array of files to which to append.
 * @param path Directory path from which to obtain files.
 * @returns True if the files contained at the given path can be obtained, else false.
 */
static bool __get_entries_linux(directory_t *directory, const char *path)
{
    DIR *directory_handle = opendir(path);
    if (NULL == directory_handle) return false;
    struct dirent *information;
    while (NULL != (information = readdir(directory_handle)))
    {
        if (strcmp(information->d_name, ".") == 0 || strcmp(information->d_name, "..") == 0) continue;
        char full_path[PATH_MAX];
        int result = snprintf(full_path, sizeof(full_path), "%s/%s", path, information->d_name);
        if (result < 0 || (size_t)result >= sizeof(full_path))
        {
            closedir(directory_handle);
            return false;
        }
        struct stat file_information;
        if (stat(full_path, &file_information) != 0)
        {
            closedir(directory_handle);
            return false;
        }
        path_t entry_path = path_from(full_path);
        entry_t entry = entry_init(entry_path);
        if (S_ISDIR(file_information.st_mode))
        {
            entry.type = DIRECTORY_ENTRY_TYPE;
            directory_append(directory, entry);
            if (!__get_entries_linux(directory, full_path))
            {
                closedir(directory_handle);
                return false;
            }
        }
        else
        {
            entry.type = FILE_ENTRY_TYPE;
            directory_append(directory, entry);
        }
    }
    closedir(directory_handle);
    return true;
}
#endif // _WIN32

/**
 * @brief Construct a new directory at a given root.
 * @param root Root of the directory.
 * @returns A directory at the given root.
 * @exception If the underlying entry array can not be allocated, an `AllocationError` is printed to standard error and the programme exits.
 */
directory_t directory_init(path_t root)
{
    return directory_init_with_capacity(root, DIRECTORY_CAPACITY);
}

/**
 * @brief Construct a new directory at a given root with a given initial capacity.
 * @param root Root of the directory.
 * @param capacity Initial capacity of the directory.
 * @returns A directory at the given root with the given capacity.
 * @exception If the underlying entry array can not be allocated, an `AllocationError` is printed to standard error and the programme exits.
 */
directory_t directory_init_with_capacity(path_t root, size_t capacity)
{
    size_t clamped_capacity = NUMERIC_CLAMP(capacity, 1, SIZE_MAX);
    entry_t *entries = (entry_t *)malloc(clamped_capacity * sizeof(entry_t));
    if (NULL == entries)
    {
        fprintf(stderr, "AllocationError: Can not allocate enough memory for the array of entries.\n");
        exit(1);
    }
    return (directory_t)
    {
        .root = root,
        .capacity = clamped_capacity,
        .size = 0,
        .entries = entries
    };
}

/**
 * @brief Append an entry to the directory.
 * @param directory Directory to which to append.
 * @param entry Entry from which to append.
 * @exception If the directory can not be reallocated, an `AllocationError` is printed to standard error and the programme exits.
 */
void directory_append(directory_t *directory, entry_t entry)
{
    if (directory->size >= directory->capacity)
    {
        directory_resize(directory);
    }
    directory->entries[directory->size++] = entry;
}

/**
 * @brief Fill a directory with its filesystem entries.
 * @param directory Directory to populate.
 * @returns True if the entries can be obtained, otherwise false.
 */
bool directory_fill(directory_t *directory)
{
#ifdef _WIN32
    wchar_t wide_path[PATH_MAXIMUM] = {0};
    if (!__utf8_to_utf16(wide_path, sizeof(wide_path) / sizeof(wide_path[0]), passtr(&directory->root))) return false;
    return __get_entries_windows(directory, wide_path);
#else
    return __get_entries_linux(directory, passtr(&directory->root));
#endif
}

/**
 * @brief Obtain a pointer to an entry at a given index.
 * @param directory Directory from which to access.
 * @param index Index at which the directory is to be accessed.
 * @exception If the index is outside of the bounds of the directory, an `IndexError` is printed to standard error and the programme exits.
 */
entry_t *directory_at(directory_t *directory, size_t index)
{
    if (index >= directory->size)
    {
        fprintf(stderr, "IndexError: Can not access directory of size %zu at index %zu.\n", directory->size, index);
        directory_delete(directory);
        exit(1);
    }
    return &directory->entries[index];
}

/**
 * @brief Resize a given directory by a factor of two.
 * @param directory Directory to resize.
 * @exception If the directory can not be reallocated, an `AllocationError` is printed to standard error and the programme exits.
 */
void directory_resize(directory_t *directory)
{
    directory_resize_by(directory, 2);
}

/**
 * @brief Resize a given directory by an exponential factor.
 * @param directory Directory to resize.
 * @param scaler Exponential scaler by which to resize the directory. Values less than `2` cause no operation.
 * @exception If the resulting capacity would overflow `size_t`, an `OverflowError` is printed to `stderr` and the programme exits after the given directory is deallocated.
 * @exception If the directory can not be reallocated, an `AllocationError` is printed to `stderr` and the programme exits after the given directory is deallocated.
 */
void directory_resize_by(directory_t *directory, size_t scaler)
{
    if (scaler < 2) return;
    else if (directory->capacity > __safe_builder_size_divide(SIZE_MAX, scaler))
    {
        fprintf(stderr, "OverflowError: The capacity has overflown its type.\n");
        directory_delete(directory);
        exit(1);
    }
    directory->capacity *= scaler;
    if (directory->capacity > __safe_builder_size_divide(SIZE_MAX, sizeof(entry_t)))
    {
        fprintf(stderr, "OverflowError: The directory allocation size has overflown its type.\n");
        directory_delete(directory);
        exit(1);
    }
    directory->entries = (entry_t *)realloc(directory->entries, directory->capacity * sizeof(entry_t));
    if (NULL == directory->entries)
    {
        fprintf(stderr, "AllocationError: Can not reallocate the directory.\n");
        directory_delete(directory);
        exit(1);
    }
}

/**
 * @brief Remove an entry from a given directory at a given index.
 * @param directory Directory from which to remove.
 * @param index Index at which to remove an entry.
 * @exception If the given index is outside of the bounds of the directory, an `IndexError` is printed to standard error and the programme exits.
 */
void directory_remove(directory_t *directory, size_t index)
{
    if (index >= directory->size)
    {
        fprintf(stderr, "IndexError: Can not remove from directory of size %zu at index %zu.\n", directory->size, index);
        directory_delete(directory);
        exit(1);
    }

    string_builder_delete(&directory->entries[index].content);

    for (size_t current = index; current + 1 < directory->size; current++)
    {
        directory->entries[current] = directory->entries[current + 1];
    }

    directory->size--;
}

/**
 * @brief Determine if the given directory is empty.
 * @param directory Directory to evaluate.
 * @returns True if the given directory is evaluated to be empty, else false.
 */
bool directory_empty(const directory_t *directory)
{
    return directory->size == 0 || directory->entries == NULL;
}

/**
 * @brief Deallocate a directory.
 * @param directory Directory to deallocate.
 */
void directory_delete(directory_t *directory)
{
    if (!directory->entries) return;
    for (size_t i = 0; i < directory->size; ++i)
    {
        string_builder_delete(&directory->entries[i].content);
    }
    free(directory->entries);
    directory->entries = NULL;
}

#if defined(__cplusplus)
}
#endif

#endif // DIRECTORY_IMPLEMENTATION