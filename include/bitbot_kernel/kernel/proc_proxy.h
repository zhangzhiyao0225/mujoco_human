#ifndef PROC_PROXY_H
#define PROC_PROXY_H

#include <utility>
#include "typedecl.h"

namespace bitbot
{
template<typename D, typename T>
struct ProcDataAdaptor
{
    ResCodeEnumType operator()(T && data, void *userData)
    {
        ResCodeEnumType (D::*ff)(T&&, void *) = &D::Proc;
        return (static_cast<D &>(*this).*ff)(std::forward<T &&>(data), userData);
    }
};


template<typename D, typename T, typename... Args>
struct ProcDataWithVarArgsAdaptor
{
    ResCodeEnumType operator()(T && data, void *userData, Args&&... args)
    {
        ResCodeEnumType (D::*ff)(T&&, void *, Args&& ...) = &D::VarProc;
        return (static_cast<D &>(*this).*ff)(std::forward<T&&>(data), userData, std::forward<Args>(args)...);
    }
};
}

#endif // PROC_PROXY_H
