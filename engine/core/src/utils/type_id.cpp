#include <engine/utils/type_id.h>

#include <EASTL/unordered_map.h>

#include <mutex>

namespace engine::utils
{
    namespace
    {
        struct types_storage_data
        {
            eastl::unordered_map<std::string, type_id, eastl::string_hash<std::string>> storage{};
            std::mutex mutex{};
        };
        types_storage_data& GetStorageData()
        {
            static types_storage_data data;
            return data;
        }
    }

    type_id get_type_id(const std::string_view name)
    {
        auto& [storage, mutex] = GetStorageData();
        const std::lock_guard lock(mutex);
        const auto [iter, inserted] = storage.try_emplace(std::string(name), storage.size());
        return iter->second;
    }

    std::string_view get_type_name(const type_id id)
    {
        auto& [storage, mutex] = GetStorageData();
        const std::lock_guard lock(mutex);
        const auto iter = eastl::find_if(storage.begin(), storage.end(), [id](const eastl::pair<std::string, type_id>& pair) {
            return pair.second == id;
        });
        return iter != storage.end() ? iter->first : std::string_view{};
    }
}
