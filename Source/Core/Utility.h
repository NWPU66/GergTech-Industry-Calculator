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
