#pragma once

///Will be called in Debug mode when no callback handler was registered for an active interrupt.
///May be overwritten by user.
void unhandled_handler() noexcept;

///Will be called at last when a hard fault interrupt occurs.
///May be overwritten by user.
[[noreturn]] void error_handler() noexcept;
