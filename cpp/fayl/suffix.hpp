#ifndef SUFFIX_HPP_
#define SUFFIX_HPP_

#include <cstdint> // std::uint8_t

#include <string> // std::string
#include <optional> // std::optional, std::nullopt

#include "doc.hpp" // ! NEEDED FOR NAMESPACE DOCUMENTATION

namespace polutils
{
    namespace fayl
    {
        /** @brief Representation of a file suffix i.e. ".go", ".c", ".h", et cetera. */
        enum class suffix_t : std::uint8_t
        {
            A,
            ASM,
            BAT,
            C,
            CLASS,
            CPP,
            CS,
            CSS,
            CSV,
            DB,
            DLL,
            EXE,
            GO,
            GZ,
            HEADER,
            HTML,
            JAR,
            JAVA,
            JS,
            JSON,
            LIB,
            LOG,
            MAN,
            MD,
            NONE,
            O,
            PY,
            RS,
            SH,
            SO,
            SQL,
            TAR,
            TEX,
            TOML,
            TXT,
            XML,
            YAML,
            ZIP
        };

        /**
         * @brief Obtain a suffix from a given string.
         * @param suffix String representation of the path suffix.
         * @returns A suffix value of the given string.
         * @exception If the given string suffix does not exist in the mapping, a `polutils::ValueError` is thrown.
         */
        std::optional<suffix_t> string_to_suffix(std::string_view suffix);

        /**
         * @brief Obtain a string representation of a given suffix.
         * @param suffix Suffix to represent as a string.
         * @returns A string value of the given suffix.
         * @exception If the given suffix does not exist in the mapping, a `polutils::ValueError` is thrown.
         */
        std::optional<std::string_view> suffix_to_string(suffix_t suffix);

        /**
         * @brief Determine if a given suffix string is valid.
         * @returns True if the given suffix string has been defined in the mapping, else false.
         */
        bool suffix_is_valid(std::string_view suffix) noexcept;
    }
}

#endif // SUFFIX_HPP_

#ifdef SUFFIX_IMPLEMENTATION

#include <unordered_map> // std::unordered_map

namespace
{
    /**
     * @brief Mapping of a static string view to a suffix value.
     */
    static const std::unordered_map<std::string_view, polutils::fayl::suffix_t> __string_suffix = {
        {"",      polutils::fayl::suffix_t::NONE},
        {"7z",    polutils::fayl::suffix_t::ZIP},
        {"a",     polutils::fayl::suffix_t::A},
        {"asm",   polutils::fayl::suffix_t::ASM},
        {"bat",   polutils::fayl::suffix_t::BAT},
        {"c",     polutils::fayl::suffix_t::C},
        {"class", polutils::fayl::suffix_t::CLASS},
        {"cpp",   polutils::fayl::suffix_t::CPP},
        {"cs",    polutils::fayl::suffix_t::CS},
        {"css",   polutils::fayl::suffix_t::CSS},
        {"csv",   polutils::fayl::suffix_t::CSV},
        {"db",    polutils::fayl::suffix_t::DB},
        {"dll",   polutils::fayl::suffix_t::DLL},
        {"exe",   polutils::fayl::suffix_t::EXE},
        {"go",    polutils::fayl::suffix_t::GO},
        {"gz",    polutils::fayl::suffix_t::GZ},
        {"h",     polutils::fayl::suffix_t::HEADER},
        {"hpp",   polutils::fayl::suffix_t::HEADER},
        {"html",  polutils::fayl::suffix_t::HTML},
        {"jar",   polutils::fayl::suffix_t::JAR},
        {"java",  polutils::fayl::suffix_t::JAVA},
        {"js",    polutils::fayl::suffix_t::JS},
        {"json",  polutils::fayl::suffix_t::JSON},
        {"lib",   polutils::fayl::suffix_t::LIB},
        {"log",   polutils::fayl::suffix_t::LOG},
        {"0", polutils::fayl::suffix_t::MAN},
        {"0p", polutils::fayl::suffix_t::MAN},
        {"1", polutils::fayl::suffix_t::MAN},
        {"1p", polutils::fayl::suffix_t::MAN},
        {"2", polutils::fayl::suffix_t::MAN},
        {"2type", polutils::fayl::suffix_t::MAN},
        {"2const", polutils::fayl::suffix_t::MAN},
        {"3", polutils::fayl::suffix_t::MAN},
        {"3p", polutils::fayl::suffix_t::MAN},
        {"3x", polutils::fayl::suffix_t::MAN},
        {"3const", polutils::fayl::suffix_t::MAN},
        {"3type", polutils::fayl::suffix_t::MAN},
        {"3head", polutils::fayl::suffix_t::MAN},
        {"4", polutils::fayl::suffix_t::MAN},
        {"5", polutils::fayl::suffix_t::MAN},
        {"6", polutils::fayl::suffix_t::MAN},
        {"7", polutils::fayl::suffix_t::MAN},
        {"8", polutils::fayl::suffix_t::MAN},
        {"md",    polutils::fayl::suffix_t::MD},
        {"o",     polutils::fayl::suffix_t::O},
        {"py",    polutils::fayl::suffix_t::PY},
        {"rar",   polutils::fayl::suffix_t::ZIP},
        {"rs",    polutils::fayl::suffix_t::RS},
        {"sh",    polutils::fayl::suffix_t::SH},
        {"so",    polutils::fayl::suffix_t::SO},
        {"sql",   polutils::fayl::suffix_t::SQL},
        {"tar",   polutils::fayl::suffix_t::TAR},
        {"tex",   polutils::fayl::suffix_t::TEX},
        {"toml",  polutils::fayl::suffix_t::TOML},
        {"txt",   polutils::fayl::suffix_t::TXT},
        {"xml",   polutils::fayl::suffix_t::XML},
        {"yaml",  polutils::fayl::suffix_t::YAML},
        {"yml",   polutils::fayl::suffix_t::YAML},
        {"zip",   polutils::fayl::suffix_t::ZIP},
    };

    /**
     * @brief Mapping of a suffix value to a static string view.
     */
    static std::unordered_map<polutils::fayl::suffix_t, std::string_view> __suffix_string = {
        {polutils::fayl::suffix_t::A,      "a"},
        {polutils::fayl::suffix_t::ASM,    "asm"},
        {polutils::fayl::suffix_t::BAT,    "bat"},
        {polutils::fayl::suffix_t::C,      "c"},
        {polutils::fayl::suffix_t::CLASS,  "class"},
        {polutils::fayl::suffix_t::CPP,    "cpp"},
        {polutils::fayl::suffix_t::CS,     "cs"},
        {polutils::fayl::suffix_t::CSS,    "css"},
        {polutils::fayl::suffix_t::CSV,    "csv"},
        {polutils::fayl::suffix_t::DB,     "db"},
        {polutils::fayl::suffix_t::DLL,    "dll"},
        {polutils::fayl::suffix_t::EXE,    "exe"},
        {polutils::fayl::suffix_t::GO,     "go"},
        {polutils::fayl::suffix_t::GZ,     "gz"},
        {polutils::fayl::suffix_t::HEADER, "h"},
        {polutils::fayl::suffix_t::HTML,   "html"},
        {polutils::fayl::suffix_t::JAR,    "jar"},
        {polutils::fayl::suffix_t::JAVA,   "java"},
        {polutils::fayl::suffix_t::JS,     "js"},
        {polutils::fayl::suffix_t::JSON,   "json"},
        {polutils::fayl::suffix_t::LIB,    "lib"},
        {polutils::fayl::suffix_t::LOG,    "log"},
        {polutils::fayl::suffix_t::MD,     "md"},
        {polutils::fayl::suffix_t::NONE,   ""},
        {polutils::fayl::suffix_t::O,      "o"},
        {polutils::fayl::suffix_t::PY,     "py"},
        {polutils::fayl::suffix_t::RS,     "rs"},
        {polutils::fayl::suffix_t::SH,     "sh"},
        {polutils::fayl::suffix_t::SO,     "so"},
        {polutils::fayl::suffix_t::SQL,    "sql"},
        {polutils::fayl::suffix_t::TAR,    "tar"},
        {polutils::fayl::suffix_t::TEX,    "tex"},
        {polutils::fayl::suffix_t::TOML,   "toml"},
        {polutils::fayl::suffix_t::TXT,    "txt"},
        {polutils::fayl::suffix_t::XML,    "xml"},
        {polutils::fayl::suffix_t::YAML,   "yaml"},
        {polutils::fayl::suffix_t::ZIP,    "zip"},
    };
}

namespace polutils
{
    namespace fayl
    {
        /**
         * @brief Obtain a suffix from a given string.
         * @param suffix String representation of the path suffix.
         * @returns A suffix value of the given string.
         * @exception If the given string suffix does not exist in the mapping, a `polutils::ValueError` is thrown.
         */
        std::optional<suffix_t> string_to_suffix(std::string_view suffix)
        {
            if (!suffix_is_valid(suffix)) return std::nullopt;
            return __string_suffix.at(suffix);
        }

        /**
         * @brief Obtain a string representation of a given suffix.
         * @param suffix Suffix to represent as a string.
         * @returns A string value of the given suffix.
         * @exception If the given suffix does not exist in the mapping, a `polutils::ValueError` is thrown.
         */
        std::optional<std::string_view> suffix_to_string(suffix_t suffix)
        {
            if (__suffix_string.find(suffix) == __suffix_string.end()) return std::nullopt;
            return __suffix_string.at(suffix);
        }

        /**
         * @brief Determine if a given suffix string is valid.
         * @returns True if the given suffix string has been defined in the mapping, else false.
         */
        bool suffix_is_valid(std::string_view suffix) noexcept
        {
            return __string_suffix.find(suffix) != __string_suffix.end();
        }
    }
}

#endif // SUFFIX_IMPLEMENTATION