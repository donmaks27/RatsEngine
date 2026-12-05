#pragma once

#include <engine/engine_export.h>

#include <fmt/format.h>

namespace engine::log
{
    enum class type : std::uint8_t { log, info, warning, error, fatal };

    RATS_ENGINE_EXPORT void print(type t, std::string_view msg);
    template<typename... Args>
    void print(const type t, fmt::format_string<Args...> fmtStr, Args&&... args)
    {
        fmt::memory_buffer buffer;
        fmt::format_to(std::back_inserter(buffer), fmtStr, std::forward<Args>(args)...);
        log::print(t, std::string_view(buffer.data(), buffer.size()));
    }

    inline void log(const std::string_view msg) { log::print(type::log, msg); }
    template<typename... Args>
    void log(fmt::format_string<Args...> fmtStr, Args&&... args) { log::print(type::log, fmtStr, std::forward<Args>(args)...); }

    inline void info(const std::string_view msg) { log::print(type::info, msg); }
    template<typename... Args>
    void info(fmt::format_string<Args...> fmtStr, Args&&... args) { log::print(type::info, fmtStr, std::forward<Args>(args)...); }

    inline void warning(const std::string_view msg) { log::print(type::warning, msg); }
    template<typename... Args>
    void warning(fmt::format_string<Args...> fmtStr, Args&&... args) { log::print(type::warning, fmtStr, std::forward<Args>(args)...); }

    inline void error(const std::string_view msg) { log::print(type::error, msg); }
    template<typename... Args>
    void error(fmt::format_string<Args...> fmtStr, Args&&... args) { log::print(type::error, fmtStr, std::forward<Args>(args)...); }

    inline void fatal(const std::string_view msg) { log::print(type::fatal, msg); }
    template<typename... Args>
    void fatal(fmt::format_string<Args...> fmtStr, Args&&... args) { log::print(type::fatal, fmtStr, std::forward<Args>(args)...); }

    class RATS_ENGINE_EXPORT logger final
    {
    public:
        constexpr logger() = default;
        constexpr explicit logger(const std::string_view category)
        {
	        if (!category.empty())
	        {
                m_prefix = '[';
                m_prefix += category;
                m_prefix += "] ";
	        }
        }
        constexpr logger(const std::string_view category, const logger& parent)
        {
            if (category.empty())
            {
                m_prefix = parent.m_prefix;
            }
            else
            {
                std::string_view parentPrefix = parent.m_prefix;
                if (!parentPrefix.empty())
                {
                    parentPrefix.remove_suffix(1);
                }
                m_prefix = parentPrefix;
                m_prefix += '[';
                m_prefix += category;
                m_prefix += "] ";
            }
        }
        constexpr logger(const logger&) = default;
        constexpr logger(logger&&) noexcept = default;
        constexpr ~logger() = default;

        constexpr logger& operator=(const logger&) = default;
        constexpr logger& operator=(logger&&) noexcept = default;

        void print(const type t, std::string_view msg) const
        {
            fmt::memory_buffer buffer;
            fmt::format_to(std::back_inserter(buffer), "{}{}", m_prefix, msg);
            log::print(t, std::string_view(buffer.data(), buffer.size()));
        }
        template<typename... Args>
        void print(const type t, fmt::format_string<Args...> fmtStr, Args&&... args) const
        {
            fmt::memory_buffer buffer;
            fmt::format_to(std::back_inserter(buffer), "{}", m_prefix);
            fmt::format_to(std::back_inserter(buffer), fmtStr, std::forward<Args>(args)...);
            log::print(t, std::string_view(buffer.data(), buffer.size()));
        }

        void log(const std::string_view msg) const { print(type::log, msg); }
        template<typename... Args>
        void log(fmt::format_string<Args...> fmtStr, Args&&... args) const { this->print(type::log, fmtStr, std::forward<Args>(args)...); }

        void info(const std::string_view msg) const { print(type::info, msg); }
        template<typename... Args>
        void info(fmt::format_string<Args...> fmtStr, Args&&... args) const { this->print(type::info, fmtStr, std::forward<Args>(args)...); }

        void warning(const std::string_view msg) const { print(type::warning, msg); }
        template<typename... Args>
        void warning(fmt::format_string<Args...> fmtStr, Args&&... args) const { this->print(type::warning, fmtStr, std::forward<Args>(args)...); }

        void error(const std::string_view msg) const { print(type::error, msg); }
        template<typename... Args>
        void error(fmt::format_string<Args...> fmtStr, Args&&... args) const { this->print(type::error, fmtStr, std::forward<Args>(args)...); }

        void fatal(const std::string_view msg) const { print(type::fatal, msg); }
        template<typename... Args>
        void fatal(fmt::format_string<Args...> fmtStr, Args&&... args) const { this->print(type::fatal, fmtStr, std::forward<Args>(args)...); }

    private:

        std::string m_prefix;
    };

    class RATS_ENGINE_EXPORT logger_container
    {
    protected:

        constexpr logger_container() = default;
        constexpr logger_container(const logger_container&) = default;
        constexpr logger_container(logger_container&&) noexcept = default;
        constexpr ~logger_container() = default;

        constexpr logger_container& operator=(const logger_container&) = default;
        constexpr logger_container& operator=(logger_container&&) noexcept = default;

        void set_logger(logger l) { m_logger = std::move(l); }
        [[nodiscard]] const log::logger& logger() const { return m_logger; }

        void log(const std::string_view msg) const { m_logger.log(msg); }
        template<typename... Args>
        void log(fmt::format_string<Args...> fmtStr, Args&&... args) const { m_logger.log(fmtStr, std::forward<Args>(args)...); }

        void log_info(const std::string_view msg) const { m_logger.info(msg); }
        template<typename... Args>
        void log_info(fmt::format_string<Args...> fmtStr, Args&&... args) const { m_logger.info(fmtStr, std::forward<Args>(args)...); }

        void log_warning(const std::string_view msg) const { m_logger.warning(msg); }
        template<typename... Args>
        void log_warning(fmt::format_string<Args...> fmtStr, Args&&... args) const { m_logger.warning(fmtStr, std::forward<Args>(args)...); }

        void log_error(const std::string_view msg) const { m_logger.error(msg); }
        template<typename... Args>
        void log_error(fmt::format_string<Args...> fmtStr, Args&&... args) const { m_logger.error(fmtStr, std::forward<Args>(args)...); }

        void log_fatal(const std::string_view msg) const { m_logger.fatal(msg); }
        template<typename... Args>
        void log_fatal(fmt::format_string<Args...> fmtStr, Args&&... args) const { m_logger.fatal(fmtStr, std::forward<Args>(args)...); }

    private:

        log::logger m_logger;
    };
}