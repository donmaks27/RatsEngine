#include <engine/utils/type_id.h>

#include <mutex>
#include <string>
#include <unordered_map>

namespace engine::utils
{
    type_id get_type_id(const std::string_view name)
    {
        static std::mutex mutex;
        static std::unordered_map<std::string, type_id> types;
        const std::lock_guard lock(mutex);
        const auto [iter, inserted] = types.try_emplace(std::string(name), types.size());
        return iter->second;
    }
}