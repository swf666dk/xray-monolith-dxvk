// Small Linux glue: minimal ICU ucnv subset (UTF-16 <-> charset via iconv)
// plus misc stubs referenced by the engine (XR_EARLY_INIT, ODE trimesh colliders).
#ifndef _WIN32

#include <unicode/ucnv.h>
#include <iconv.h>
#include <cerrno>
#include <cstdlib>
#include <cstring>
#include <cstdint>
#include <vector>

struct UConverter
{
    char name[64];
    iconv_t to_u16;
    iconv_t from_u16;
};

static int32_t xr_iconv_to_u16(const char* name, const char* src, int32_t src_len,
                               UChar* dest, int32_t dest_cap, UErrorCode* err)
{
    iconv_t cd = iconv_open("UTF-16LE", name);
    if (cd == (iconv_t)-1)
    {
        if (err)
            *err = U_FILE_ACCESS_ERROR;
        return 0;
    }
    std::vector<char> out;
    size_t inleft = (size_t)(src_len < 0 ? (int32_t)strlen(src) : src_len);
    const char* inptr = src;
    char buf[4096];
    bool overflow = false;
    for (;;)
    {
        char* outp = buf;
        size_t outleft = sizeof(buf);
        size_t r = iconv(cd, const_cast<char**>(&inptr), &inleft, &outp, &outleft);
        out.insert(out.end(), buf, outp);
        if (r == (size_t)-1)
        {
            if (errno == E2BIG)
                continue;
            iconv_close(cd);
            if (err)
                *err = U_INVALID_CHAR_FOUND;
            return 0;
        }
        break;
    }
    iconv_close(cd);
    int32_t units = (int32_t)(out.size() / 2);
    if (dest_cap < units + 1)
    {
        if (err)
            *err = U_BUFFER_OVERFLOW_ERROR;
        return units + 1;
    }
    if (units > 0)
        memcpy(dest, out.data(), (size_t)units * 2);
    dest[units] = 0;
    if (err)
        *err = U_ZERO_ERROR;
    return units;
}

static int32_t xr_iconv_from_u16(const char* name, const UChar* src, int32_t src_len,
                                 char* dest, int32_t dest_cap, UErrorCode* err)
{
    iconv_t cd = iconv_open(name, "UTF-16LE");
    if (cd == (iconv_t)-1)
    {
        if (err)
            *err = U_FILE_ACCESS_ERROR;
        return 0;
    }
    size_t inleft = (size_t)(src_len < 0 ? 0 : src_len) * 2;
    const char* inptr = reinterpret_cast<const char*>(src);
    std::vector<char> out;
    char buf[4096];
    for (;;)
    {
        char* outp = buf;
        size_t outleft = sizeof(buf);
        size_t r = iconv(cd, const_cast<char**>(&inptr), &inleft, &outp, &outleft);
        out.insert(out.end(), buf, outp);
        if (r == (size_t)-1)
        {
            if (errno == E2BIG)
                continue;
            iconv_close(cd);
            if (err)
                *err = U_INVALID_CHAR_FOUND;
            return 0;
        }
        break;
    }
    iconv_close(cd);
    if (dest_cap < (int32_t)out.size() + 1)
    {
        if (err)
            *err = U_BUFFER_OVERFLOW_ERROR;
        return (int32_t)out.size() + 1;
    }
    if (!out.empty())
        memcpy(dest, out.data(), out.size());
    dest[out.size()] = 0;
    if (err)
        *err = U_ZERO_ERROR;
    return (int32_t)out.size();
}

extern "C"
{

    UConverter* ucnv_open(const char* converterName, UErrorCode* err)
    {
        if (!converterName)
            converterName = "UTF-8";
        UConverter* cnv = (UConverter*)calloc(1, sizeof(UConverter));
        if (!cnv)
        {
            if (err)
                *err = U_MEMORY_ALLOCATION_ERROR;
            return nullptr;
        }
        strncpy(cnv->name, converterName, sizeof(cnv->name) - 1);
        if (err)
            *err = U_ZERO_ERROR;
        return cnv;
    }

    void ucnv_close(UConverter* converter)
    {
        free(converter);
    }

    int32_t ucnv_toUChars(UConverter* cnv, UChar* dest, int32_t destCapacity,
                          const char* src, int32_t srcLength, UErrorCode* pErrorCode)
    {
        if (!cnv || !dest)
        {
            if (pErrorCode)
                *pErrorCode = U_ILLEGAL_ARGUMENT_ERROR;
            return 0;
        }
        return xr_iconv_to_u16(cnv->name, src, srcLength, dest, destCapacity, pErrorCode);
    }

    int32_t ucnv_fromUChars(UConverter* cnv, char* dest, int32_t destCapacity,
                            const UChar* src, int32_t srcLength, UErrorCode* pErrorCode)
    {
        if (!cnv || !dest)
        {
            if (pErrorCode)
                *pErrorCode = U_ILLEGAL_ARGUMENT_ERROR;
            return 0;
        }
        return xr_iconv_from_u16(cnv->name, src, srcLength, dest, destCapacity, pErrorCode);
    }

    // X-Ray / LuaJIT custom allocator early init is Windows-only.
    void XR_EARLY_INIT()
    {
    }

} // extern "C"

// ODE trimesh colliders are omitted from the trimmed vendored ODE tree.
struct dxGeom;
struct dContactGeom;
int dCollideTTL(dxGeom*, dxGeom*, int, dContactGeom*, int)
{
    return 0;
}
int dCollideRTL(dxGeom*, dxGeom*, int, dContactGeom*, int)
{
    return 0;
}
int dCollideCCTL(dxGeom*, dxGeom*, int, dContactGeom*, int)
{
    return 0;
}

#endif // !_WIN32
