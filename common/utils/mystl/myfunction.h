#ifndef MYFUNCTION_H
#define MYFUNCTION_H

#include <utils/mystl/common.h>

#include <memory>
#include <utility>
#include <type_traits>

namespace my {

template <typename Signature>
class function;

template <typename R, typename... Args>
class function<R(Args...)> {
    std::shared_ptr<void> storage_;
    R (*invoke_)(void*, Args...) = nullptr;

public:
    function() noexcept = default;
    function(std::nullptr_t) noexcept {}

    template <typename F, typename = std::enable_if_t<!std::is_same_v<std::decay_t<F>, function>>>
    function(F&& f) {
        using DecayedF = std::decay_t<F>;
        storage_ = std::allocate_shared<DecayedF>(mystl::ArenaAllocator<DecayedF>{}, std::forward<F>(f));
        invoke_ = [](void* ptr, Args... args) -> R {
            return (*static_cast<DecayedF*>(ptr))(std::forward<Args>(args)...);
        };
    }

    R operator()(Args... args) const { return invoke_(storage_.get(), std::forward<Args>(args)...); }
    explicit operator bool() const noexcept { return static_cast<bool>(storage_); }
};

} // namespace my

#endif // MYFUNCTION_H
