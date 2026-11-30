#pragma once


namespace mycel::meta
{

// 1. Primary template
template <typename T>
struct class_from_member_fn;

// 2. Specialization for member function pointers
template <typename ReturnType, typename ClassType, typename... Args>
struct class_from_member_fn<ReturnType(ClassType::*)(Args...) noexcept> {
    using type = ClassType;
};

// 3. Specialization for const member function pointers
template <typename ReturnType, typename ClassType, typename... Args>
struct class_from_member_fn<ReturnType(ClassType::*)(Args...) const noexcept> {
    using type = ClassType;
};

}