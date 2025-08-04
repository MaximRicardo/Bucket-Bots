#pragma once

#pragma once

/* Macros to quickly create vector types
 * Requires the vector struct contains a pointer elems, an isize_t size and
 * an isize_t capacity, like so:
 *
 * struct ExampleVec {
 *    T *elems;
 *    isize_t size;
 *    isize_t capacity;
 * };
 *
 * NOTE: VecStruct MUST BE A STRUCT, NOT A TYPE!
 */

// don't believe clangd's lies, this header is necessary!
#include "isize.h"

#include <stddef.h>
#include <stdlib.h>

// can be chained together with typedef for convenience
#define VECTORIMPL_CREATE_STRUCT(name, ElemType)                               \
    struct name {                                                              \
        ElemType *elems;                                                       \
        isize_t size;                                                          \
        isize_t capacity;                                                      \
    }

#define VECTORIMPL_ALLOC_SPACE                                                 \
    do {                                                                       \
        while (self->size >= self->capacity) {                                 \
            self->capacity = self->capacity > 0 ? self->capacity * 2 : 1;      \
            self->elems =                                                      \
                realloc(self->elems, self->capacity * sizeof(*self->elems));   \
        }                                                                      \
    } while (0)

#define DEFINE_VECTORIMPL_FUNCS(VecStruct, ElemType)                           \
    DEFINE_VECTORIMPL_INIT(VecStruct)                                          \
    DEFINE_VECTORIMPL_DEINIT(VecStruct, ElemType)                              \
    DEFINE_VECTORIMPL_PUSH_BACK(VecStruct, ElemType)                           \
    DEFINE_VECTORIMPL_PUSH_FRONT(VecStruct, ElemType)                          \
    DEFINE_VECTORIMPL_POP_BACK(VecStruct, ElemType)                            \
    DEFINE_VECTORIMPL_BACK(VecStruct, ElemType)                                \
    DEFINE_VECTORIMPL_BACK_PTR(VecStruct, ElemType)                            \
    DEFINE_VECTORIMPL_ERASE(VecStruct, ElemType)                               \
    DEFINE_VECTORIMPL_INSERT(VecStruct, ElemType)

#define DECLARE_VECTORIMPL_FUNCS(VecStruct, ElemType)                          \
    struct VecStruct VecStruct(void);                                          \
    /* free_func gets called on all elements before freeing the vector */      \
    void VecStruct##_deinit(struct VecStruct *self,                            \
                            void free_func(ElemType *));                       \
    void VecStruct##_push_back(struct VecStruct *self, ElemType value);        \
    void VecStruct##_push_front(struct VecStruct *self, ElemType value);       \
    void VecStruct##_pop_back(struct VecStruct *self,                          \
                              void free_func(ElemType *));                     \
    ElemType VecStruct##_back(struct VecStruct *self);                         \
    ElemType *VecStruct##_back_ptr(struct VecStruct *self);                    \
    void VecStruct##_erase(struct VecStruct *self, isize_t erase_idx,          \
                           void free_func(ElemType *));                        \
    void VecStruct##_insert(struct VecStruct *self, isize_t insert_idx,        \
                            ElemType value);

#define DEFINE_VECTORIMPL_INIT(VecStruct)                                      \
    struct VecStruct VecStruct(void)                                           \
    {                                                                          \
        struct VecStruct var;                                                  \
        var.elems = NULL;                                                      \
        var.size = 0;                                                          \
        var.capacity = 0;                                                      \
        return var;                                                            \
    }

/* DOESN'T FREE ALL THE INDIVIDUAL ELEMENTS! */
#define DEFINE_VECTORIMPL_DEINIT(VecStruct, ElemType)                          \
    void VecStruct##_deinit(struct VecStruct *self,                            \
                            void free_func(ElemType *))                        \
    {                                                                          \
        if (free_func) {                                                       \
            for (isize_t i = 0; i < self->size; ++i)                           \
                free_func(&self->elems[i]);                                    \
        }                                                                      \
        self->capacity = 0;                                                    \
        free(self->elems);                                                     \
    }

#define DEFINE_VECTORIMPL_PUSH_BACK(VecStruct, ElemType)                       \
    void VecStruct##_push_back(struct VecStruct *self, ElemType value)         \
    {                                                                          \
        ++self->size;                                                          \
        VECTORIMPL_ALLOC_SPACE;                                                \
        self->elems[self->size - 1] = value;                                   \
    }

#define DEFINE_VECTORIMPL_PUSH_FRONT(VecStruct, ElemType)                      \
    void VecStruct##_push_front(struct VecStruct *self, ElemType value)        \
    {                                                                          \
        isize_t i;                                                             \
        ++self->size;                                                          \
        VECTORIMPL_ALLOC_SPACE;                                                \
        for (i = self->size - 1; i > 0; --i) {                                 \
            self->elems[i] = self->elems[i - 1];                               \
        }                                                                      \
        self->elems[0] = value;                                                \
    }

/* optionally, free_func can be NULL, in which case no freeing is done */
#define DEFINE_VECTORIMPL_POP_BACK(VecStruct, ElemType)                        \
    void VecStruct##_pop_back(struct VecStruct *self,                          \
                              void free_func(ElemType *))                      \
    {                                                                          \
        if (free_func)                                                         \
            free_func(&self->elems[self->size - 1]);                           \
        --self->size;                                                          \
    }

#define DEFINE_VECTORIMPL_BACK(VecStruct, ElemType)                            \
    ElemType VecStruct##_back(struct VecStruct *self)                          \
    {                                                                          \
        return self->elems[self->size - 1];                                    \
    }

#define DEFINE_VECTORIMPL_BACK_PTR(VecStruct, ElemType)                        \
    ElemType *VecStruct##_back_ptr(struct VecStruct *self)                     \
    {                                                                          \
        return &self->elems[self->size - 1];                                   \
    }

#define DEFINE_VECTORIMPL_ERASE(VecStruct, ElemType)                           \
    void VecStruct##_erase(struct VecStruct *self, isize_t erase_idx,          \
                           void free_func(ElemType *))                         \
    {                                                                          \
        isize_t i;                                                             \
        if (free_func)                                                         \
            free_func(&self->elems[(erase_idx)]);                              \
        for (i = erase_idx; self->size > 1 && i < self->size - 1; ++i) {       \
            self->elems[i] = self->elems[i + 1];                               \
        }                                                                      \
        --self->size;                                                          \
    }

#define DEFINE_VECTORIMPL_INSERT(VecStruct, ElemType)                          \
    void VecStruct##_insert(struct VecStruct *self, isize_t insert_idx,        \
                            ElemType value)                                    \
    {                                                                          \
        isize_t i;                                                             \
        ++self->size;                                                          \
        VECTORIMPL_ALLOC_SPACE;                                                \
        for (i = self->size - 1; i > insert_idx; --i) {                        \
            self->elems[i] = self->elems[i - 1];                               \
        }                                                                      \
        self->elems[insert_idx] = value;                                       \
    }
