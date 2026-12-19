#pragma once

#include <engine/core.h>
#include <engine/utils/method_ptr.h>

#include <EASTL/functional.h>
#include <EASTL/vector.h>

#include <limits>
#include <type_traits>

namespace engine::utils
{
    using delegate_handler_t = std::uint32_t;
    constexpr delegate_handler_t invalid_delegate_handler = std::numeric_limits<delegate_handler_t>::max();

    template<typename... Args>
    class base_delegate
    {
    protected:
        base_delegate() = default;
        ~base_delegate() = default;
    public:
        base_delegate(const base_delegate&) = delete;
        base_delegate(base_delegate&&) = delete;

        base_delegate& operator=(const base_delegate&) = delete;
        base_delegate& operator=(base_delegate&&) noexcept = delete;

        using callback_t = eastl::function<void(Args...)>;
        template<typename T>
        using method_pointer_t = void (T::*)(Args...);
        template<typename T>
        using const_method_pointer_t = void (T::*)(Args...) const;

        delegate_handler_t bind(callback_t&& func)
        {
            if (func == nullptr) [[unlikely]]
            {
                return invalid_delegate_handler;
            }

            const auto handler = get_next_handler();
            m_callbacks.push_back(callback_info{
                .callback = std::forward<callback_t>(func),
                .handler = handler
            });
            m_hasNewCallbacks = true;
            return handler;
        }
        template<typename T>
        delegate_handler_t bind(T* object, method_pointer_t<T> method)
        {
            return bind_method(object, method);
        }
        template<typename T>
        delegate_handler_t bind(const T* object, const_method_pointer_t<T> method)
        {
            return bind_method(object, method);
        }

        [[nodiscard]] bool is_bind(const delegate_handler_t handler) const
        {
            const auto iter = find_callback_info(handler);
            return (iter != m_callbacks.end()) && !iter->pendingRemove;
        }
        template<typename T>
        [[nodiscard]] bool is_bind(T* object, method_pointer_t<T> method) const
        {
            const auto methodIter = find_method_info(object, method);
            if (methodIter == m_methodPointers.end())
            {
                return false;
            }
            return is_bind(methodIter->handler);
        }
        template<typename T>
        [[nodiscard]] bool is_bind(const T* object, const_method_pointer_t<T> method) const
        {
            const auto methodIter = find_method_info(object, method);
            return methodIter != m_methodPointers.end() && is_bind(methodIter->handler);
        }

        void unbind(const delegate_handler_t handler)
        {
            const auto iter = find_callback_info(handler);
            if (iter != m_callbacks.end())
            {
                iter->pendingRemove = true;
                m_hasPendingRemoveCallbacks = true;
            }
        }
        template<typename T>
        void unbind(T* object, method_pointer_t<T> method)
        {
            const auto methodIter = find_method_info(object, method);
            if (methodIter != m_methodPointers.end())
            {
                unbind(methodIter->handler);
            }
        }
        template<typename T>
        void unbind(const T* object, const_method_pointer_t<T> method)
        {
            const auto methodIter = find_method_info(object, method);
            if (methodIter != m_methodPointers.end())
            {
                unbind(methodIter->handler);
            }
        }

    protected:

        void _invoke(Args... args) const
        {
            update_callbacks();

            const auto callbackCount = m_callbacks.size();
            for (std::size_t index = 0; index < callbackCount; index++)
            {
                const auto& info = m_callbacks[index];
                if (info.invokable && !info.pendingRemove)
                {
                    m_callbacks[index].callback(std::forward<Args>(args)...);
                }
            }
        }

    private:

        struct callback_info
        {
            callback_t callback;
            delegate_handler_t handler = invalid_delegate_handler;

            bool invokable = false;
            bool pendingRemove = false;
        };

        struct method_pointer_info
        {
            method_ptr<void, Args...> methodPointer;
            const void* object = nullptr;
            delegate_handler_t handler = invalid_delegate_handler;

            template<typename T, typename Method>
            [[nodiscard]] bool equal(const T* otherObject, Method otherMethod) const
            {
                return (object == otherObject) && (methodPointer == otherMethod);
            }
        };

        // These vectors always sorted by handler
        mutable eastl::vector<callback_info> m_callbacks;
        mutable eastl::vector<method_pointer_info> m_methodPointers;

        mutable bool m_hasNewCallbacks = false;
        mutable bool m_hasPendingRemoveCallbacks = false;


        [[nodiscard]] delegate_handler_t get_next_handler() const
        {
            const auto lastHandler = !m_callbacks.empty() ? m_callbacks.back().handler : invalid_delegate_handler;
            RATS_ENGINE_ASSERT(m_callbacks.empty() || (lastHandler != invalid_delegate_handler));
            return lastHandler + 1;
        }

        [[nodiscard]] decltype(m_callbacks)::const_iterator find_callback_info(const delegate_handler_t handler) const
        {
            const auto iter = eastl::lower_bound(m_callbacks.begin(), m_callbacks.end(), handler,
                [](const callback_info& info, const delegate_handler_t h) {
                    return info.handler < h;
                });
            return (iter != m_callbacks.end()) && (iter->handler == handler) ? iter : m_callbacks.end();
        }
        [[nodiscard]] decltype(m_callbacks)::iterator find_callback_info(const delegate_handler_t handler)
        {
            const auto iter = eastl::lower_bound(m_callbacks.begin(), m_callbacks.end(), handler,
                [](const callback_info& info, const delegate_handler_t h) {
                    return info.handler < h;
                });
            return (iter != m_callbacks.end()) && (iter->handler == handler) ? iter : m_callbacks.end();
        }

        [[nodiscard]] decltype(m_methodPointers)::const_iterator find_method_info(const delegate_handler_t handler) const
        {
            const auto iter = eastl::lower_bound(m_methodPointers.begin(), m_methodPointers.end(), handler,
                [](const method_pointer_info& info, const delegate_handler_t h) {
                    return info.handler < h;
                });
            return (iter != m_methodPointers.end()) && (iter->handler == handler) ? iter : m_methodPointers.end();
        }
        template<typename T, typename Method>
        [[nodiscard]] decltype(m_methodPointers)::const_iterator find_method_info(const T* object, Method method) const
        {
            return eastl::find_if(m_methodPointers.begin(), m_methodPointers.end(),
                [object, method](const method_pointer_info& info) {
                    return info.equal(object, method);
                });
        }

        template<typename T, typename Method>
        delegate_handler_t bind_method(T* object, Method method)
        {
            if (object == nullptr || method == nullptr) [[unlikely]]
            {
                return invalid_delegate_handler;
            }

            const auto methodIter = find_method_info(object, method);
            if (methodIter != m_methodPointers.end())
            {
                return methodIter->handler;
            }

            const auto handler = get_next_handler();
            auto& pointerInfo = m_methodPointers.push_back();
            pointerInfo.object = object;
            pointerInfo.methodPointer = method;
            pointerInfo.handler = handler;

            m_callbacks.push_back(callback_info{
                .callback = [this, handler](Args... args) {
                    const auto i = find_method_info(handler);
                    if (i != m_methodPointers.end())
                    {
                        if constexpr (std::is_const_v<T>)
                        {
                            i->methodPointer.invoke(static_cast<T*>(i->object), std::forward<Args>(args)...);
                        }
                        else
                        {
                            i->methodPointer.invoke(static_cast<T*>(const_cast<void*>(i->object)), std::forward<Args>(args)...);
                        }
                    }
                },
                .handler = handler
            });
            m_hasNewCallbacks = true;
            return handler;
        }

        void update_callbacks() const
        {
            if (m_hasPendingRemoveCallbacks)
            {
                auto methodIter = m_methodPointers.begin();
                for (auto iter = m_callbacks.begin(); iter != m_callbacks.end();)
                {
                    if (!iter->pendingRemove)
                    {
                        ++iter;
                        continue;
                    }

                    const auto methodIter1 = eastl::find_if(methodIter, m_methodPointers.end(), [h = iter->handler](const method_pointer_info& info) {
                        return info.handler == h;
                    });
                    if (methodIter1 != m_methodPointers.end())
                    {
                        methodIter = m_methodPointers.erase(methodIter1);
                    }
                    iter = m_callbacks.erase(iter);
                }

                m_hasPendingRemoveCallbacks = false;
            }
            if (m_hasNewCallbacks)
            {
                for (auto& info : m_callbacks)
                {
                    info.invokable = true;
                }
                m_hasNewCallbacks = false;
            }
        }
    };

    template<typename... Args>
    class delegate final : public base_delegate<Args...>
    {
    public:
        delegate() = default;
        delegate(const delegate&) = delete;
        delegate(delegate&&) = delete;
        ~delegate() = default;

        delegate& operator=(const delegate&) = delete;
        delegate& operator=(delegate&&) = delete;

        void invoke(Args... args) { this->_invoke(std::forward<Args>(args)...); }
    };
}

#define RATS_ENGINE_DELEGATE_HELPER(DelegateName, ParamTypes, ParamNames, Params)   \
    class DelegateName final : public engine::utils::base_delegate<ParamTypes>      \
    {                                                                               \
    public:                                                                         \
        DelegateName() = default;                                                   \
        DelegateName(const DelegateName&) = delete;                                 \
        DelegateName(DelegateName&&) = delete;                                      \
        ~DelegateName() = default;                                                  \
        DelegateName& operator=(const DelegateName&) = delete;                      \
        DelegateName& operator=(DelegateName&&) = delete;                           \
        void invoke(Params) const { _invoke(ParamNames); }                          \
    }
#define RATS_ENGINE_DELEGATE_HELPER_CONCAT(...) __VA_ARGS__

#define RATS_ENGINE_DELEGATE(DelegateName) RATS_ENGINE_DELEGATE_HELPER(DelegateName, , , )

#define RATS_ENGINE_DELEGATE1(DelegateName, ArgType1, ArgName1) \
    RATS_ENGINE_DELEGATE_HELPER(DelegateName,                   \
        RATS_ENGINE_DELEGATE_HELPER_CONCAT(ArgType1),           \
        RATS_ENGINE_DELEGATE_HELPER_CONCAT(ArgName1),           \
        RATS_ENGINE_DELEGATE_HELPER_CONCAT(ArgType1 ArgName1)   \
    )

#define RATS_ENGINE_DELEGATE2(DelegateName, ArgType1, ArgName1, ArgType2, ArgName2) \
    RATS_ENGINE_DELEGATE_HELPER(DelegateName,                                       \
        RATS_ENGINE_DELEGATE_HELPER_CONCAT(ArgType1, ArgType2),                     \
        RATS_ENGINE_DELEGATE_HELPER_CONCAT(ArgName1, ArgName2),                     \
        RATS_ENGINE_DELEGATE_HELPER_CONCAT(ArgType1 ArgName1, ArgType2 ArgName2)    \
    )

#define RATS_ENGINE_DELEGATE3(DelegateName, ArgType1, ArgName1, ArgType2, ArgName2, ArgType3, ArgName3) \
    RATS_ENGINE_DELEGATE_HELPER(DelegateName,                                                           \
        RATS_ENGINE_DELEGATE_HELPER_CONCAT(ArgType1, ArgType2, ArgType3),                               \
        RATS_ENGINE_DELEGATE_HELPER_CONCAT(ArgName1, ArgName2, ArgName3),                               \
        RATS_ENGINE_DELEGATE_HELPER_CONCAT(ArgType1 ArgName1, ArgType2 ArgName2, ArgType3 ArgName3)     \
    )

#define RATS_ENGINE_DELEGATE4(DelegateName, ArgType1, ArgName1, ArgType2, ArgName2, ArgType3, ArgName3, ArgType4, ArgName4) \
    RATS_ENGINE_DELEGATE_HELPER(DelegateName,                                                                               \
        RATS_ENGINE_DELEGATE_HELPER_CONCAT(ArgType1, ArgType2, ArgType3, ArgType4),                                         \
        RATS_ENGINE_DELEGATE_HELPER_CONCAT(ArgName1, ArgName2, ArgName3, ArgName4),                                         \
        RATS_ENGINE_DELEGATE_HELPER_CONCAT(ArgType1 ArgName1, ArgType2 ArgName2, ArgType3 ArgName3, ArgType4 ArgName4)      \
    )

#define RATS_ENGINE_DELEGATE5(DelegateName, ArgType1, ArgName1, ArgType2, ArgName2, ArgType3, ArgName3, ArgType4, ArgName4, ArgType5, ArgName5) \
    RATS_ENGINE_DELEGATE_HELPER(DelegateName,                                                                                                   \
        RATS_ENGINE_DELEGATE_HELPER_CONCAT(ArgType1, ArgType2, ArgType3, ArgType4, ArgType5),                                                   \
        RATS_ENGINE_DELEGATE_HELPER_CONCAT(ArgName1, ArgName2, ArgName3, ArgName4, ArgName5),                                                   \
        RATS_ENGINE_DELEGATE_HELPER_CONCAT(ArgType1 ArgName1, ArgType2 ArgName2, ArgType3 ArgName3, ArgType4 ArgName4, ArgType5 ArgName5)       \
    )
