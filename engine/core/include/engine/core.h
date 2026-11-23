#pragma once

#include <engine/engine_export.h>
#include <engine/config.h>
#include <engine/eastl_config.h>

#include <engine/utils/log.h>

#include <cassert>
#include <cstddef>
#include <cstdint>

namespace engine
{
	// Maximum size of a pointer-to-member-function (PMF), detected at compile time per compiler.
	// MSVC: up to 24 bytes for classes with multiple/virtual inheritance + interface inheritance.
	// GCC/Clang: up to 16 bytes for classes with multiple/virtual inheritance.
	// Simple single-inheritance classes: sizeof(void*) (typically 8 bytes).
#if defined(_MSC_VER)
	constexpr std::uint8_t max_pmf_size = 24;
	constexpr std::uint8_t max_pmf_align = 8;
#elif defined(__GNUC__) || defined(__clang__)
	constexpr std::uint8_t max_pmf_size = 16;
	constexpr std::uint8_t max_pmf_align = 8;
#else
	constexpr std::uint8_t max_pmf_size = 16;
	constexpr std::uint8_t max_pmf_align = 8;
#endif

	[[nodiscard]] constexpr log::logger logger_engine() { return log::logger("engine"); }
}

#define RATS_ENGINE_ASSERT(expr) assert(expr)
