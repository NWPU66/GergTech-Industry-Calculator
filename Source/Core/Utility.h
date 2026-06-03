#pragma once

#define CONFIG_SINGLETON(className)                                            \
public:                                                                        \
  static className &GetInstance() {                                            \
    static className instance;                                                 \
    return instance;                                                           \
  }                                                                            \
                                                                               \
private:                                                                       \
  className() = default;                                                       \
  ~className() = default;                                                      \
  className(const className &) = delete;                                       \
  className &operator=(const className &) = delete;                            \
  className(className &&) = delete;                                            \
  className &operator=(className &&) = delete;

#define SKIP_AT_FIRST_TIME(func)                                               \
  if (static bool b = true; b) {                                               \
    b = false;                                                                 \
  } else {                                                                     \
    func;                                                                      \
  }

#define INVOKE_ONCE(func)                                                      \
  if (static bool b = true; b) {                                               \
    b = false;                                                                 \
    func;                                                                      \
  }
