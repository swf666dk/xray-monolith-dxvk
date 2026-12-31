#pragma once
#ifndef _WIN32
#include "d3d9.h"

// D3DXMATRIX matches D3D row-major 4x4 layout (same memory layout as Fmatrix).
typedef struct D3DXMATRIX
{
    float m[4][4];
} D3DXMATRIX;
typedef struct D3DXPLANE
{
    float a, b, c, d;
} D3DXPLANE;
typedef struct D3DXVECTOR3
{
    float x, y, z;
} D3DXVECTOR3;
typedef struct D3DXVECTOR4
{
    float x, y, z, w;
} D3DXVECTOR4;

inline int D3DXGetFVFVertexSize(uint32_t fvf)
{
    int size = 0;
    uint32_t pos = fvf & D3DFVF_POSITION_MASK;
    switch (pos)
    {
    case D3DFVF_XYZ:
        size += 3 * 4;
        break;
    case D3DFVF_XYZRHW:
        size += 4 * 4;
        break;
    case D3DFVF_XYZB1:
        size += 4 * 4;
        break;
    case D3DFVF_XYZB2:
        size += 5 * 4;
        break;
    case D3DFVF_XYZB3:
        size += 6 * 4;
        break;
    case D3DFVF_XYZB4:
        size += 7 * 4;
        break;
    case D3DFVF_XYZB5:
        size += 8 * 4;
        break;
    case D3DFVF_XYZW:
        size += 4 * 4;
        break;
    default:
        break;
    }
    if (fvf & D3DFVF_NORMAL)
        size += 3 * 4;
    if (fvf & D3DFVF_PSIZE)
        size += 4;
    if (fvf & D3DFVF_DIFFUSE)
        size += 4;
    if (fvf & D3DFVF_SPECULAR)
        size += 4;
    uint32_t numTex = (fvf & D3DFVF_TEXCOUNT_MASK) >> D3DFVF_TEXCOUNT_SHIFT;
    for (uint32_t i = 0; i < numTex; ++i)
    {
        uint32_t fmt = (fvf >> (16 + i * 2)) & 0x3;
        int dim = 2;
        if (fmt == D3DFVF_TEXTUREFORMAT1)
            dim = 1;
        else if (fmt == D3DFVF_TEXTUREFORMAT3)
            dim = 3;
        else if (fmt == D3DFVF_TEXTUREFORMAT4)
            dim = 4;
        size += dim * 4;
    }
    return size;
}

inline int D3DXGetDeclLength(const D3DVERTEXELEMENT9* decl)
{
    int n = 0;
    while (decl[n].Stream != 0xFF)
        ++n;
    return n;
}

inline int D3DXGetDeclVertexSize(const D3DVERTEXELEMENT9* decl, int stream)
{
    int maxEnd = 0;
    for (int i = 0; decl[i].Stream != 0xFF; ++i)
    {
        if (decl[i].Stream != stream)
            continue;
        int sz = 0;
        switch (decl[i].Type)
        {
        case D3DDECLTYPE_FLOAT1:
            sz = 4;
            break;
        case D3DDECLTYPE_FLOAT2:
            sz = 8;
            break;
        case D3DDECLTYPE_FLOAT3:
            sz = 12;
            break;
        case D3DDECLTYPE_FLOAT4:
            sz = 16;
            break;
        case D3DDECLTYPE_D3DCOLOR:
            sz = 4;
            break;
        case D3DDECLTYPE_UBYTE4:
            sz = 4;
            break;
        case D3DDECLTYPE_SHORT2:
            sz = 4;
            break;
        case D3DDECLTYPE_SHORT4:
            sz = 8;
            break;
        case D3DDECLTYPE_UBYTE4N:
            sz = 4;
            break;
        case D3DDECLTYPE_SHORT2N:
            sz = 4;
            break;
        case D3DDECLTYPE_SHORT4N:
            sz = 8;
            break;
        case D3DDECLTYPE_USHORT2N:
            sz = 4;
            break;
        case D3DDECLTYPE_USHORT4N:
            sz = 8;
            break;
        case D3DDECLTYPE_UDEC3:
            sz = 4;
            break;
        case D3DDECLTYPE_DEC3N:
            sz = 4;
            break;
        case D3DDECLTYPE_FLOAT16_2:
            sz = 4;
            break;
        case D3DDECLTYPE_FLOAT16_4:
            sz = 8;
            break;
        default:
            sz = 0;
            break;
        }
        if (decl[i].Offset + sz > maxEnd)
            maxEnd = decl[i].Offset + sz;
    }
    return maxEnd;
}

inline int D3DXDeclaratorFromFVF(uint32_t fvf, D3DVERTEXELEMENT9* out)
{
    int n = 0;
    D3DVERTEXELEMENT9& e0 = out[n++];
    e0.Stream = 0;
    e0.Offset = 0;
    e0.Method = D3DDECLMETHOD_DEFAULT;
    uint32_t pos = fvf & D3DFVF_POSITION_MASK;
    switch (pos)
    {
    case D3DFVF_XYZ:
        e0.Type = D3DDECLTYPE_FLOAT3;
        e0.Usage = D3DDECLUSAGE_POSITION;
        e0.UsageIndex = 0;
        break;
    case D3DFVF_XYZRHW:
        e0.Type = D3DDECLTYPE_FLOAT4;
        e0.Usage = D3DDECLUSAGE_POSITIONT;
        e0.UsageIndex = 0;
        break;
    case D3DFVF_XYZW:
        e0.Type = D3DDECLTYPE_FLOAT4;
        e0.Usage = D3DDECLUSAGE_POSITION;
        e0.UsageIndex = 0;
        break;
    default:
        e0.Type = D3DDECLTYPE_FLOAT3;
        e0.Usage = D3DDECLUSAGE_POSITION;
        e0.UsageIndex = 0;
        break;
    }
    int offset = D3DXGetFVFVertexSize(fvf & ~(D3DFVF_TEXCOUNT_MASK | 0xFFFF0000u));
    offset = 0;
    auto next = [&](int bytes)
    {
        offset += bytes;
    };
    // advance after position
    {
        D3DVERTEXELEMENT9 tmp[32];
        // compute position size inline
        int posSize = 0;
        switch (pos)
        {
        case D3DFVF_XYZ:
            posSize = 12;
            break;
        case D3DFVF_XYZRHW:
            posSize = 16;
            break;
        case D3DFVF_XYZB1:
            posSize = 16;
            break;
        case D3DFVF_XYZB2:
            posSize = 20;
            break;
        case D3DFVF_XYZB3:
            posSize = 24;
            break;
        case D3DFVF_XYZB4:
            posSize = 28;
            break;
        case D3DFVF_XYZB5:
            posSize = 32;
            break;
        case D3DFVF_XYZW:
            posSize = 16;
            break;
        default:
            posSize = 12;
            break;
        }
        next(posSize);
        (void)tmp;
    }
    if (fvf & D3DFVF_NORMAL)
    {
        D3DVERTEXELEMENT9& e = out[n++];
        e = {0, (WORD)offset, D3DDECLTYPE_FLOAT3, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_NORMAL, 0};
        next(12);
    }
    if (fvf & D3DFVF_PSIZE)
    {
        D3DVERTEXELEMENT9& e = out[n++];
        e = {0, (WORD)offset, D3DDECLTYPE_FLOAT1, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_PSIZE, 0};
        next(4);
    }
    if (fvf & D3DFVF_DIFFUSE)
    {
        D3DVERTEXELEMENT9& e = out[n++];
        e = {0, (WORD)offset, D3DDECLTYPE_D3DCOLOR, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_COLOR, 0};
        next(4);
    }
    if (fvf & D3DFVF_SPECULAR)
    {
        D3DVERTEXELEMENT9& e = out[n++];
        e = {0, (WORD)offset, D3DDECLTYPE_D3DCOLOR, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_COLOR, 1};
        next(4);
    }
    uint32_t numTex = (fvf & D3DFVF_TEXCOUNT_MASK) >> D3DFVF_TEXCOUNT_SHIFT;
    for (uint32_t i = 0; i < numTex; ++i)
    {
        uint32_t fmt = (fvf >> (16 + i * 2)) & 0x3;
        BYTE type = D3DDECLTYPE_FLOAT2;
        int sz = 8;
        if (fmt == D3DFVF_TEXTUREFORMAT1)
        {
            type = D3DDECLTYPE_FLOAT1;
            sz = 4;
        }
        else if (fmt == D3DFVF_TEXTUREFORMAT3)
        {
            type = D3DDECLTYPE_FLOAT3;
            sz = 12;
        }
        else if (fmt == D3DFVF_TEXTUREFORMAT4)
        {
            type = D3DDECLTYPE_FLOAT4;
            sz = 16;
        }
        D3DVERTEXELEMENT9& e = out[n++];
        e = {0, (WORD)offset, type, D3DDECLMETHOD_DEFAULT, D3DDECLUSAGE_TEXCOORD, (BYTE)i};
        next(sz);
    }
    out[n] = D3DDECL_END();
    return n + 1;
}

// 4x4 matrix inversion (row-major, same convention as D3DXMatrixInverse)
inline D3DXMATRIX* D3DXMatrixInverse(D3DXMATRIX* pOut, float* pDeterminant, const D3DXMATRIX* pM)
{
    double a[4][8];
    for (int r = 0; r < 4; ++r)
    {
        for (int c = 0; c < 4; ++c)
            a[r][c] = pM->m[r][c];
        for (int c = 0; c < 4; ++c)
            a[r][4 + c] = (r == c) ? 1.0 : 0.0;
    }
    double det = 1.0;
    for (int col = 0; col < 4; ++col)
    {
        int piv = col;
        for (int r = col + 1; r < 4; ++r)
            if (fabs(a[r][col]) > fabs(a[piv][col]))
                piv = r;
        if (fabs(a[piv][col]) < 1e-20)
        {
            if (pDeterminant)
                *pDeterminant = 0.f;
            memset(pOut, 0, sizeof(*pOut));
            return pOut;
        }
        if (piv != col)
        {
            for (int c = 0; c < 8; ++c)
            {
                double t = a[col][c];
                a[col][c] = a[piv][c];
                a[piv][c] = t;
            }
            det = -det;
        }
        double d = a[col][col];
        det *= d;
        for (int c = 0; c < 8; ++c)
            a[col][c] /= d;
        for (int r = 0; r < 4; ++r)
        {
            if (r == col)
                continue;
            double f = a[r][col];
            if (f == 0.0)
                continue;
            for (int c = 0; c < 8; ++c)
                a[r][c] -= f * a[col][c];
        }
    }
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 4; ++c)
            pOut->m[r][c] = (float)a[r][4 + c];
    if (pDeterminant)
        *pDeterminant = (float)det;
    return pOut;
}

#endif // !_WIN32
