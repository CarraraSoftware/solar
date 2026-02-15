#include <stdlib.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>

#ifndef CARR_VEC_H_
#define CARR_VEC_H_

#define CARR_VEC_INITIAL_CAP 256

#ifdef CARR_VEC_WITH_PREFIX

#define carr_vec_realloc vec_realloc
#define carr_vec_init    vec_init
#define carr_vec_at      vec_at
#define carr_vec_append  vec_append
#define carr_vec_insert  vec_insert
#define carr_vec_delete  vec_delete
#define carr_vec_pop     vec_pop
#define carr_vec_popat   vec_popat

#endif // CARR_VEC_WITH_PREFIX

// struct {
//      void* items
//      size_t len
//      size_t cap
// }


#define vec_realloc(vec)                                                         \
do {                                                                             \
    size_t new_cap;                                                              \
    if ((vec)->cap > 0) {                                                        \
        new_cap = (vec)->cap * 2;                                                \
    } else {                                                                     \
        new_cap = CARR_VEC_INITIAL_CAP;                                          \
    }                                                                            \
    (vec)->items = reallocarray((vec)->items, new_cap, sizeof (vec)->items[0] ); \
    (vec)->cap = new_cap;                                                        \
} while (0)

#define vec_new(vec_type, item_type) \
do {                   \
    vec_type it = {    \
        .items = NULL, \
        .len   = 0,    \
        .cap   = 0,    \
    };                 \
    vec_realloc(&it);  \
} while (0)


#define vec_free(vec)    \
do {                     \
    free((vec)->items);  \
    (vec)->items = NULL; \
} while (0)

#define vec_init(vec)    \
do {                     \
    (vec)->items = NULL; \
    (vec)->len   = 0;    \
    (vec)->cap   = 0;    \
} while (0)

#define vec_at(vec, idx, item)      \
do {                                \
    if (idx >= (vec)->len) {        \
        printf("ERROR:%s:%d Vec out of bound access. Len = %zu and index = %zu\n", __FILE_NAME__, __LINE__, (vec)->len, (idx));\
        exit(1);                    \
    }                               \
    *(item) = (vec)->items[idx];    \
} while (0)

#define vec_append(vec, item)          \
do {                                   \
    if ((vec)->len + 1 > (vec)->cap) { \
        vec_realloc((vec));            \
    }                                  \
    (vec)->items[(vec)->len++] = item; \
} while (0)

#define vec_insert(vec, item, idx)                            \
do {                                                          \
    if (idx > (vec)->len) {                                   \
        printf("ERROR:%s:%d Vec out of bound access. Len = %zu and index = %zu\n", __FILE_NAME__, __LINE__, (vec)->len, idx);\
        exit(1);                                              \
    }                                                         \
                                                              \
    if (idx == (vec)->len) {                                  \
        vec_append((vec), item);                              \
        break;                                                \
    }                                                         \
                                                              \
    if ((vec)->len + 1 > (vec)->cap) {                        \
        vec_realloc((vec));                                   \
    }                                                         \
                                                              \
    size_t n   = ((vec)->len - idx) * sizeof( (vec)->items ); \
    void* src  = (vec)->items + idx;                          \
    void* dest = (vec)->items + (idx + 1);                    \
    memmove(dest, src, n);                                    \
    (vec)->items[idx] = item;                                 \
    (vec)->len++;                                             \
} while (0)


#define vec_delete(vec, idx)                                      \
do {                                                              \
    if (idx >= (vec)->len) {                                      \
        break;                                                    \
    }                                                             \
    size_t n = ((vec)->len - (idx + 1)) * sizeof((vec)->items[0]);\
    void* dest = (vec)->items + idx;                              \
    void* src = (vec)->items + (idx + 1);                         \
    memmove(dest, src, n);                                        \
    (vec)->len--;                                                 \
} while (0)

#define vec_pop(vec, res)            \
do {                                 \
    if ((vec)->len == 0) {           \
        printf("ERROR:%s:%d Cannot pop item out of an empty vector\n", __FILE_NAME__, __LINE__);\
        exit(2);                     \
    }                                \
    size_t idx = (vec)->len - 1;     \
    *(res) = vec_at((vec), idx);     \
    vec_delete((vec), idx);          \
} while (0)

#define vec_popat(vec, idx, res) \
do {                             \
    vec_at((vec), (idx), (res)); \
    vec_delete((vec), (idx));    \
} while (0)

#endif // CARR_VEC_H_
