//
// Created by jetbrains on 12/30/20.
//

#ifndef RF_CJSON_DEFINES_H
#define RF_CJSON_DEFINES_H
#if defined(_MSC_VER)
/* work around MSVC error C2322: '...' address of dllimport '...' is not static */
static void * CJSON_CDECL internal_malloc(size_t size)
{
    return malloc(size);
}
static void CJSON_CDECL internal_free(void *pointer)
{
    free(pointer);
}
static void * CJSON_CDECL internal_realloc(void *pointer, size_t size)
{
    return realloc(pointer, size);
}
#else
#define internal_malloc pvPortMalloc
#define internal_free vPortFree
#define internal_realloc NULL
#endif

#endif //RF_CJSON_DEFINES_H
