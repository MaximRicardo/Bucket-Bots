#pragma once

/* Macros to quickly create fixed array types
 * Requires the vector struct contains a pointer elems, an isize_t size, like
 * so:
 *
 * struct ExampleVec {
 *    T *elems;
 *    isize_t size;
 * };
 *
 * NOTE: ArrayStruct MUST BE A STRUCT, NOT A TYPE!
 */

// don't believe clangd's lies, this header is necessary!
#include "isize.h"

#include <stddef.h>

// can be chained together with typedef for convenience
#define FARRAYIMPL_CREATE_STRUCT(name, ElemType)                               \
    struct name {                                                              \
        ElemType *elems;                                                       \
        isize_t size;                                                          \
    };

#define DEFINE_FARRAYIMPL_FUNCS(VecStruct, ElemType)                           \
    DEFINE_FARRAYIMPL_INIT(VecStruct)                                          \
    DEFINE_FARRAYIMPL_DEINIT(VecStruct, ElemType)                              \
    DEFINE_FARRAYIMPL_BACK(VecStruct, ElemType)                                \
    DEFINE_FARRAYIMPL_BACK_PTR(VecStruct, ElemType)

#define DECLARE_FARRAYIMPL_FUNCS(ArrayStruct, ElemType)                        \
    struct ArrayStruct ArrayStruct(isize_t size);                              \
    /* free_func gets called on all elements before freeing the vector */      \
    void ArrayStruct##_deinit(struct ArrayStruct *self,                        \
                              void free_func(ElemType *));                     \
    struct ArrayStruct ArrayStruct##_back(struct ArrayStruct *self);           \
    struct ArrayStruct *ArrayStruct##_back_ptr(struct ArrayStruct *self);

#define DEFINE_FARRAYIMPL_INIT(ArrayStruct)                                    \
    struct ArrayStruct ArrayStruct(isize_t size)                               \
    {                                                                          \
        struct ArrayStruct ret;                                                \
        ret.elems = malloc(size * sizeof(*ret.elems));                         \
        ret.size = size;                                                       \
        return ret;                                                            \
    }

#define DEFINE_FARRAYIMPL_DEINIT(ArrayStruct, ElemType)                        \
    struct ArrayStruct ArrayStruct##_deinit(struct ArrayStruct *self,          \
                                            void free_func(ElemType *))        \
    {                                                                          \
        if (free_func) {                                                       \
            for (isize_t i = 0; i < self->size; ++i)                           \
                free_func(&self->elems[i]);                                    \
        }                                                                      \
        self->size = 0;                                                        \
        free(self->elems);                                                     \
    }

#define DEFINE_FARRAYIMPL_BACK(VecStruct, ElemType)                            \
    struct ArrayStruct ArrayStruct##_back(struct ArrayStruct *self)            \
    {                                                                          \
        return self->elems[self->size - 1];                                    \
    }

#define DEFINE_FARRAYIMPL_BACK_PTR(VecStruct, ElemType)                        \
    struct ArrayStruct ArrayStruct##_back(struct ArrayStruct *self)            \
    {                                                                          \
        return &self->elems[self->size - 1];                                   \
    }
