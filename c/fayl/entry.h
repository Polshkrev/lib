#ifndef ENTRY_H
#define ENTRY_H

#if defined(__cplusplus)
extern "C" {
#endif

#define PATH_IMPLEMENTATION
#include "path.h" // path_t, passtr, path_exists

#define STRING_BUILDER_IMPLEMENTATION
#include "../collections/string_builder.h" // string_builder_t, string_builder_init, string_builder_empty, string_builder_data, string_builder_delete, string_builder_fit

/**
 * @brief Representation of a type of an entry.
 */
typedef enum
{
    NONE_ENTRY_TYPE,
    DIRECTORY_ENTRY_TYPE,
    FILE_ENTRY_TYPE,
} file_type_t;

/**
 * @brief Representation of an entry on the file system.
 */
typedef struct
{
    file_type_t type;
    path_t path;
    string_builder_t content;
} entry_t;

/**
 * @brief Represent a `file_type_t` as a string.
 * @param file_type File type to represent as a string.
 * @return The given file type as a c-string.
 */
const char *file_type_to_string(file_type_t file_type);

/**
 * @brief Construct an entry by determining the type of a given path.
 * @param path Path of the entry.
 * @returns A new entry of the given path. If the path does not exist, the `NONE_ENTRY_TYPE` is used as the entry's type.
 * @exception If the entry's content buffer can not be allocated, an `AllocationError` is printed to `stderr` and the programme exits.
 */
entry_t entry_init(path_t path);

/**
 * @brief Construct a new entry of a given type and path.
 * @param type Type of the entry to construct.
 * @param path Path of the entry.
 * @returns A new entry with the given type and path and an empty content buffer.
 * @exception If the entry's content buffer can not be allocated, an `AllocationError` is printed to `stderr` and the programme exits.
 */
entry_t entry_init_as(file_type_t type, path_t path);

/**
 * @brief Read a file's content into an entry.
 * @param entry Entry to which to set the read content.
 * @returns True if the entry's path can be successfully read, else false.
 * @exception If the entry's path does not exist, a `FileNotFoundError` is printed to `stderr` and the programme exits after the entry's content is deallocated.
 * @exception If the entry's path can not be read, an `IOError` is printed to `stderr` and the programme exits after the entry's content is deallocated.
 * @exception If the entry's content can not be reallocated, an `AllocationError` is printed to standard error and the programme exits after the entry's content is deallocated.
 */
bool entry_read(entry_t *entry);

/**
 * @brief Write a given entry's content to a persistent file.
 * @param entry Entry from which to write.
 * @returns True if the entry can be written to a file, else false.
 * @exception If the entry's path can not be read, an `IOError` is printed to `stderr` and the programme exits after the entry's content is deallocated.
 * @exception If the entry's content can not be reallocated, an `AllocationError` is printed to standard error and the programme exits after the entry's content is deallocated.
 */
bool entry_write(entry_t *entry);

/**
 * @brief Write given content to a given path.
 * @param path Path to which to write.
 * @param content Content from which to write.
 * @returns True if the given content can be written to the given path, else false.
 * @exception If the given path can not be opened, an `IOError` is printed to `stderr` and the programme exits after the given content is deallocated.
 * @exception If the given content can not be completely written, an `IOError` is printed to `stderr` and the given content is deallocated before the programme exits.
 */
bool entry_write_content_to_path(const path_t *path, string_builder_t *content);

/**
 * @brief Create a persistent file on the filesystem.
 * @param entry Entry to create.
 * @returns True if the entry's path can be created on the filesystem, else false.
 * @exception If the entry's path already exists, a `FileExistsError` is printed to `stderr` and the programme exits after the entry's content is deallocated.
 * @exception If the entry's path can not be created, an `IOError` is printed to `stderr` and the programme exits after the entry's content is deallocated.
 */
bool entry_touch(entry_t *entry);

/**
 * @brief Create a persistent directory on the filesystem.
 * @param entry Entry to create.
 * @returns True if the entry's path can be created on the filesystem, else false.
 * @exception If the entry's path already exists, a `FileExistsError` is printed to `stderr` and the programme exits after the entry's content is deallocated.
 */
bool entry_make_directory(entry_t *entry);

/**
 * @brief Generic entry creation dispatch.
 * @param entry Entry to create.
 * @returns True if the entry's path can be created on the filesystem, else false.
 * @exception If the entry's path already exists, a `FileExistsError` is printed to `stderr` and the programme exits after the entry's content is deallocated.
 * @exception If the entry's path can not be created, an `IOError` is printed to `stderr` and the programme exits after the entry's content is deallocated.
 */
bool entry_create(entry_t *entry);

/**
 * @brief Generic entry removal dispatch.
 * @param entry Entry to remove.
 * @returns True if the entry's path can be removed, else false.
 * @exception If the entry's path does not exist, a `FileNotFoundError` is printed to `stderr` and the programme exits after the entry's content is deallocated.
 */
bool entry_remove(entry_t *entry);

/**
 * @brief Remove directory on the filesystem.
 * @param entry Entry to remove.
 * @returns True if the entry's path can be removed, else false.
 * @exception If the entry's path does not exist, a `FileNotFoundError` is printed to `stderr` and the programme exits after the entry's content is deallocated.
 */
bool entry_remove_directory(entry_t *entry);

/**
 * @brief Remove a file on the filesystem.
 * @param entry Entry to remove.
 * @returns True if the entry's path can be removed, else false.
 * @exception If the entry's path does not exist, a `FileNotFoundError` is printed to `stderr` and the programme exits after the entry's content is deallocated.
 */
bool entry_remove_file(entry_t *entry);

/**
 * @brief Copy a file entry from a given source to a given destination.
 * @param source Source entry from which to copy.
 * @param destination Destination entry to which to copy.
 * @return True if the source entry can be copied to the destination entry, else false.
 * @exception If the source's path does not exist, a `FileNotFoundError` is printed to `stderr` and the programme exits after the source and destination entries' content is deallocated.
 * @exception If the destination's path already exists, a `FileExistsError` is printed to `stderr` and the programme exits after the source and destination entries' content is deallocated.
 * @exception If the source's path can not be read, an `IOError` is printed to `stderr` and the programme exits after the source's content is deallocated.
 * @exception If the destination's content can not be reallocated, an `AllocationError` is printed to `stderr` and the programme exits after the destination's content is deallocated.
 */
bool entry_copy(entry_t *source, entry_t *destination);

/**
 * @brief Move a file entry from a given source to a given destination.
 * @param source Source entry from which to move.
 * @param destination Destination entry to which to move.
 * @return True if the source entry can be moved to the destination entry, else false.
 * @exception If the source's path does not exist, a `FileNotFoundError` is printed to `stderr` and the programme exits after the source and destination entries' content is deallocated.
 * @exception If the destination's path already exists, a `FileExistsError` is printed to `stderr` and the programme exits after the source and destination entries' content is deallocated.
 * @exception If the source's path can not be read, an `IOError` is printed to `stderr` and the programme exits after the source's content is deallocated.
 * @exception If the destination's content can not be reallocated, an `AllocationError` is printed to `stderr` and the programme exits after the destination's content is deallocated.
 */
bool entry_move(entry_t *source, entry_t *destination);

/**
 * @brief Obtain the size of an entry in bytes.
 * @param entry Entry from which to obtain the size.
 * @returns The size of the entry in bytes.
 * @exception If the entry's file can not be opened, an `IOError` is printed to `stderr` and the programme exits after the entry's content is deallocated.
 * @exception If the file's size can not be obtained, an `IOError` is printed to `stderr` and the programme exits after the entry's content is deallocated.
 */
size_t entry_size(entry_t *entry);

#if defined(__cplusplus)
}
#endif

#endif // ENTRY_H

#ifdef ENTRY_IMPLEMENTATION

#if defined(__cplusplus)
extern "C" {
#endif

#include <stdio.h> // FILE, SEEK_END, SEEK_SET, fclose, fopen, fprintf, fread, fwrite, fseek, ftell, remove, stderr
#include <stdlib.h> // exit
#include <stdint.h> // uintmax_t, SIZE_MAX
#include <limits.h> // LONG_MAX

#include <wchar.h>
#include <string.h>
#include <errno.h>

#ifdef _WIN32
    #include <minwindef.h> // DWORD
    #include <fileapi.h> // GetFileAttributes, INVALID_FILE_ATTRIBUTES
    #include <winnt.h> // FILE_ATTRIBUTE_DIRECTORY
    #include <direct.h> // _mkdir, _rmdir
#else
    #include <sys/stat.h> // struct stat, lstat, S_ISREG, S_ISDIR
    #include <unistd.h> // mkdir, rmdir
#endif // _WIN32

/**
 * @brief Represent a `file_type_t` as a string.
 * @param file_type File type to represent as a string.
 * @return The given file type as a c-string.
 */
const char *file_type_to_string(file_type_t file_type)
{
    switch (file_type)
    {
        case DIRECTORY_ENTRY_TYPE:
        {
            return "DIRECTORY";
        } break;
        case FILE_ENTRY_TYPE:
        {
            return "FILE";
        } break;
        default:
        {
            return "NONE";
        } break;
    }
}

#ifdef _WIN32
/**
 * @brief Convert a UTF-8 string to a UTF-16 string.
 * @param source UTF-8 string to convert.
 * @param destination Buffer receiving the UTF-16 string.
 * @param capacity Capacity of the destination buffer.
 * @returns Number of UTF-16 characters written, or 0 on failure.
 */
NODISCARD size_t __entry_utf8_to_utf16(const char *source, wchar_t *destination, size_t capacity)
{
    if (source == NULL || destination == NULL || capacity == 0) return 0;
    int count = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, source, -1, destination, (int)capacity);
    return (count > 0) ? (size_t)count : 0;
}
#endif // _WIN32


/**
 * @brief Obtain the file type of the given path. If the path does not exist, it can not be analysed.
 * @param path Path to analyse.
 * @returns The file type of the given path.
 */
static file_type_t _get_file_type(const char *path)
{
#ifdef _WIN32
    wchar_t wide_path[PATH_MAXIMUM] = {0};
    if (__path_utf8_to_utf16(path, wide_path, PATH_MAXIMUM) == 0) return false;
    DWORD attribute = GetFileAttributesW(wide_path);
    if (attribute == INVALID_FILE_ATTRIBUTES) return NONE_ENTRY_TYPE;
    else if (attribute & FILE_ATTRIBUTE_DIRECTORY) return DIRECTORY_ENTRY_TYPE;
    return FILE_ENTRY_TYPE;
#else // _WIN32
    struct stat statbuf;
    if (lstat(path, &statbuf) < 0) return NONE_ENTRY_TYPE;
    else if (S_ISREG(statbuf.st_mode)) return FILE_ENTRY_TYPE;
    else if (S_ISDIR(statbuf.st_mode)) return DIRECTORY_ENTRY_TYPE;
    return NONE_ENTRY_TYPE;
#endif // _WIN32
}

/**
 * @brief Construct an entry by determining the type of a given path.
 * @param path Path of the entry.
 * @returns A new entry of the given path. If the path does not exist, the `NONE_ENTRY_TYPE` is used as the entry's type.
 * @exception If the entry's content buffer can not be allocated, an `AllocationError` is printed to `stderr` and the programme exits.
 */
entry_t entry_init(path_t path)
{
    return entry_init_as(_get_file_type(passtr(&path)), path);
}

/**
 * @brief Construct a new entry of a given type and path.
 * @param type Type of the entry to construct.
 * @param path Path of the entry.
 * @returns A new entry with the given type and path and an empty content buffer.
 * @exception If the entry's content buffer can not be allocated, an `AllocationError` is printed to `stderr` and the programme exits.
 */
entry_t entry_init_as(file_type_t type, path_t path)
{
    return (entry_t)
    {
        .path = path,
        .type = type,
        .content = string_builder_init()
    };
}

/**
 * @brief Safely convert a given long value to a size.
 * @param value Long value to convert.
 * @param result Variable address where the end result will be stored.
 * @returns True if the value can be converted, else false.
 */
static bool _safe_long_to_size(long value, size_t *result)
{
    if (value < 0) return false;
    #if LONG_MAX > SIZE_MAX
    if ((uintmax_t)value > (uintmax_t)SIZE_MAX) return false;
    #endif
    *result = (size_t)value;
    return true;
}

/**
 * @brief Obtain the size of a given file pointer.
 * @param file Opened file pointer of which to determine the size.
 * @param result Variable address where the end result will be stored.
 * @returns True if the size can be obtained, else false.
 */
static bool _get_file_size(FILE *file, size_t *result)
{
    long current_position = ftell(file);
    if (current_position <  0) return false;
    else if (fseek(file, 0L, SEEK_END) != 0) return false;
    long size = ftell(file);
    if (size < 0) return false;
    else if (fseek(file, current_position, SEEK_SET) != 0) return false;
    return _safe_long_to_size(size, result);
}

#ifndef __IO_ENTRY_BUFFER_CAPACITY
/**
 * @brief Buffer capacaity of the io operations within the entry functions.
 */
#define __IO_ENTRY_BUFFER_CAPACITY (10 * 1024)
#endif // __IO_ENTRY_BUFFER_CAPACITY

/**
 * @brief Read the contents of a given path into a given result.
 * @param path Path from which to read.
 * @param result Buffer to which to append.
 * @exception If the given path can not be read, an `IOError` is printed to `stderr` and the programme exits after the given result is deallocated.
 * @exception If the builder can not be reallocated, an `AllocationError` is printed to standard error and the programme exits after the given result is deallocated.
 */
bool _read_file(const path_t *path, string_builder_t *result)
{
    wchar_t wide_path[PATH_MAXIMUM] = {0};
    if (__path_utf8_to_utf16(passtr(path), wide_path, PATH_MAXIMUM) == 0) return false;
    FILE *file = _wfopen(wide_path, L"rb");
    if (NULL == file) return false;
    char buffer[__IO_ENTRY_BUFFER_CAPACITY];
    size_t count;
    while ((count = fread(buffer, sizeof(char), sizeof(buffer) / sizeof(char), file)) > 0)
    {
        string_builder_append_data(result, buffer, count);
    }
    if (ferror(file))
    {
        fclose(file);
        return false;
    }
    else if (fclose(file) != 0) return false;
    string_builder_fit(result);
    return true;
}

/**
 * @brief Read a file's content into an entry.
 * @param entry Entry to which to set the read content.
 * @returns True if the entry's path can be successfully read, else false.
 * @exception If the entry's path does not exist, a `FileNotFoundError` is printed to `stderr` and the programme exits after the entry's content is deallocated.
 * @exception If the entry's path can not be read, an `IOError` is printed to `stderr` and the programme exits after the entry's content is deallocated.
 * @exception If the entry's content can not be reallocated, an `AllocationError` is printed to standard error and the programme exits after the entry's content is deallocated.
 */
bool entry_read(entry_t *entry)
{
    if (!path_exists(&entry->path))
    {
        fprintf(stderr, "FileNotFoundError: Can not find file '%s'.\n", passtr(&entry->path));
        string_builder_delete(&entry->content);
        exit(1);
    }
    else if (entry->type != FILE_ENTRY_TYPE) return false;
    return _read_file(&entry->path, &entry->content);
}

/**
 * @brief Write given content to a given path.
 * @param path Path to which to write.
 * @param content Content from which to write.
 * @returns True if the given content can be written to the given path, else false.
 * @exception If the given path can not be opened, an `IOError` is printed to `stderr` and the programme exits after the given content is deallocated.
 * @exception If the given content can not be completely written, an `IOError` is printed to `stderr` and the given content is deallocated before the programme exits.
 */
bool entry_write_content_to_path(const path_t *path, string_builder_t *content)
{
    FILE *file = fopen(passtr(path), "wb");
    if (NULL == file)
    {
        fprintf(stderr, "IOError: Can not open file: %s.\n", passtr(path));
        string_builder_delete(content);
        exit(1);
    }

    size_t count = content->size;
    size_t written = fwrite(string_builder_data(content), sizeof(char), count, file);

    if (written != count)
    {
        fprintf(stderr, "IOError: Can not write file: %s.\n", passtr(path));
        fclose(file);
        string_builder_delete(content);
        exit(1);
    }
    else if (fclose(file) != 0)
    {
        fprintf(stderr, "IOError: Can not close file: %s.\n", passtr(path));
        string_builder_delete(content);
        exit(1);
    }
    return true;
}

/**
 * @brief Write a given entry's content to a persistent file.
 * @param entry Entry from which to write.
 * @returns True if the entry can be written to a file, else false.
 * @exception If the entry's path can not be read, an `IOError` is printed to `stderr` and the programme exits after the entry's content is deallocated.
 * @exception If the entry's content can not be reallocated, an `AllocationError` is printed to standard error and the programme exits after the entry's content is deallocated.
 */
bool entry_write(entry_t *entry)
{
    return entry_write_content_to_path(&entry->path, &entry->content);
}

/**
 * @brief Copy a file entry from a given source to a given destination.
 * @param source Source entry from which to copy.
 * @param destination Destination entry to which to copy.
 * @return True if the source entry can be copied to the destination entry, else false.
 * @exception If the source's path does not exist, a `FileNotFoundError` is printed to `stderr` and the programme exits after the source and destination entries' content is deallocated.
 * @exception If the destination's path already exists, a `FileExistsError` is printed to `stderr` and the programme exits after the source and destination entries' content is deallocated.
 * @exception If the source's path can not be read, an `IOError` is printed to `stderr` and the programme exits after the source's content is deallocated.
 * @exception If the destination's content can not be reallocated, an `AllocationError` is printed to `stderr` and the programme exits after the destination's content is deallocated.
 */
bool entry_copy(entry_t *source, entry_t *destination)
{
    if (source->type != FILE_ENTRY_TYPE) return false;
    else if (destination->type != FILE_ENTRY_TYPE) return false;
    else if (!path_exists(&source->path))
    {
        fprintf(stderr, "FileNotFoundError: Can not find file %s.\n", passtr(&source->path));
        string_builder_delete(&source->content);
        string_builder_delete(&destination->content);
        exit(1);
    }
    else if (path_exists(&destination->path))
    {
        fprintf(stderr, "FileExistsError: File '%s' already exists.\n", passtr(&destination->path));
        string_builder_delete(&source->content);
        string_builder_delete(&destination->content);
        exit(1);
    }
    else if (string_builder_empty(&source->content))
    {
        if (!entry_read(source)) return false;
    }
    if (!entry_write_content_to_path(&destination->path, &source->content)) return false;
    return true;
}

/**
 * @brief Move a file entry from a given source to a given destination.
 * @param source Source entry from which to move.
 * @param destination Destination entry to which to move.
 * @return True if the source entry can be moved to the destination entry, else false.
 * @exception If the source's path does not exist, a `FileNotFoundError` is printed to `stderr` and the programme exits after the source and destination entries' content is deallocated.
 * @exception If the destination's path already exists, a `FileExistsError` is printed to `stderr` and the programme exits after the source and destination entries' content is deallocated.
 * @exception If the source's path can not be read, an `IOError` is printed to `stderr` and the programme exits after the source's content is deallocated.
 * @exception If the destination's content can not be reallocated, an `AllocationError` is printed to `stderr` and the programme exits after the destination's content is deallocated.
 */
bool entry_move(entry_t *source, entry_t *destination)
{
    if (!entry_copy(source, destination)) return false;
    return entry_remove(source);
}

/**
 * @brief Create a persistent file on the filesystem.
 * @param entry Entry to create.
 * @returns True if the entry's path can be created on the filesystem, else false.
 * @exception If the entry's path already exists, a `FileExistsError` is printed to `stderr` and the programme exits after the entry's content is deallocated.
 * @exception If the entry's path can not be created, an `IOError` is printed to `stderr` and the programme exits after the entry's content is deallocated.
 */
bool entry_touch(entry_t *entry)
{
    if (path_exists(&entry->path))
    {
        fprintf(stderr, "FileExistsError: File '%s' already exists.\n", passtr(&entry->path));
        string_builder_delete(&entry->content);
        exit(1);
    }
    else if (entry->type != FILE_ENTRY_TYPE) return false;
    FILE *file = fopen(passtr(&entry->path), "wb");
    if (NULL == file)
    {
        fprintf(stderr, "IOError: Can not open file: %s.\n", passtr(&entry->path));
        string_builder_delete(&entry->content);
        exit(1);
    }
    return fclose(file) == 0;
}

/**
 * @brief Create a persistent directory on the filesystem.
 * @param entry Entry to create.
 * @returns True if the entry's path can be created on the filesystem, else false.
 * @exception If the entry's path already exists, a `FileExistsError` is printed to `stderr` and the programme exits after the entry's content is deallocated.
 */
bool entry_make_directory(entry_t *entry)
{
    if (path_exists(&entry->path))
    {
        fprintf(stderr, "FileExistsError: File '%s' already exists.\n", passtr(&entry->path));
        string_builder_delete(&entry->content);
        exit(1);
    }
    else if (entry->type != DIRECTORY_ENTRY_TYPE) return false;
#ifdef _WIN32
    int result = _mkdir(passtr(&entry->path));
#else
    int result = mkdir(passtr(&entry->path), 0755);
#endif
    return result == 0;
}

/**
 * @brief Generic entry creation dispatch.
 * @param entry Entry to create.
 * @returns True if the entry's path can be created on the filesystem, else false.
 * @exception If the entry's path already exists, a `FileExistsError` is printed to `stderr` and the programme exits after the entry's content is deallocated.
 * @exception If the entry's path can not be created, an `IOError` is printed to `stderr` and the programme exits after the entry's content is deallocated.
 */
bool entry_create(entry_t *entry)
{
    switch (entry->type)
    {
        case DIRECTORY_ENTRY_TYPE:
        {
            return entry_make_directory(entry);
        } break;
        case FILE_ENTRY_TYPE:
        {
            return entry_touch(entry);
        } break;
        default:
        {
            return false;
        } break;
    }
}

/**
 * @brief Remove directory on the filesystem.
 * @param entry Entry to remove.
 * @returns True if the entry's path can be removed, else false.
 * @exception If the entry's path does not exist, a `FileNotFoundError` is printed to `stderr` and the programme exits after the entry's content is deallocated.
 */
bool entry_remove_directory(entry_t *entry)
{
    if (!path_exists(&entry->path))
    {
        fprintf(stderr, "FileNotFoundError: Can not find file %s.\n", passtr(&entry->path));
        string_builder_delete(&entry->content);
        exit(1);
    }
    else if (entry->type != DIRECTORY_ENTRY_TYPE) return false;
#ifdef _WIN32
    int result = _rmdir(passtr(&entry->path));
#else
    int result = rmdir(passtr(&entry->path));
#endif // _WIN32
    return result == 0;
}

/**
 * @brief Remove a file on the filesystem.
 * @param entry Entry to remove.
 * @returns True if the entry's path can be removed, else false.
 * @exception If the entry's path does not exist, a `FileNotFoundError` is printed to `stderr` and the programme exits after the entry's content is deallocated.
 */
bool entry_remove_file(entry_t *entry)
{
    if (!path_exists(&entry->path))
    {
        fprintf(stderr, "FileNotFoundError: Can not find file %s.\n", passtr(&entry->path));
        string_builder_delete(&entry->content);
        exit(1);
    }
    else if (entry->type != FILE_ENTRY_TYPE) return false;
    return remove(passtr(&entry->path)) == 0;
}

/**
 * @brief Generic entry removal dispatch.
 * @param entry Entry to remove.
 * @returns True if the entry's path can be removed, else false.
 * @exception If the entry's path does not exist, a `FileNotFoundError` is printed to `stderr` and the programme exits after the entry's content is deallocated.
 */
bool entry_remove(entry_t *entry)
{
    switch (entry->type)
    {
        case DIRECTORY_ENTRY_TYPE:
        {
            return entry_remove_directory(entry);
        } break;
        case FILE_ENTRY_TYPE:
        {
            return entry_remove_file(entry);
        } break;
        default:
        {
            return false;
        } break;
    }
}

/**
 * @brief Obtain the size of an entry in bytes.
 * @param entry Entry from which to obtain the size.
 * @returns The size of the entry in bytes.
 * @exception If the entry's file can not be opened, an `IOError` is printed to `stderr` and the programme exits after the entry's content is deallocated.
 * @exception If the file's size can not be obtained, an `IOError` is printed to `stderr` and the programme exits after the entry's content is deallocated.
 */
size_t entry_size(entry_t *entry)
{
    if (!path_exists(&entry->path)) return entry->content.size;
    FILE *file = fopen(passtr(&entry->path), "rb");
    if (NULL == file)
    {
        fprintf(stderr, "IOError: Can not open file: %s\n", passtr(&entry->path));
        string_builder_delete(&entry->content);
        exit(1);
    }
    size_t result = 0; // Size of zero is valid.
    if (!_get_file_size(file, &result))
    {
        fprintf(stderr, "IOError: Can not get size of file: %s.\n", passtr(&entry->path));
        string_builder_delete(&entry->content);
        exit(1);
    }
    fclose(file);
    return result;
}

#if defined(__cplusplus)
}
#endif

#endif // ENTRY_IMPLEMENTATION