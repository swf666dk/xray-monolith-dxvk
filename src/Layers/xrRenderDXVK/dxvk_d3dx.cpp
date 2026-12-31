// D3DX10/D3DX11 + D3DX9 math compatibility shims for the Linux DXVK renderer.
// D3DX11 texture loading is implemented by parsing the DDS container and
// creating an ID3D11Texture2D directly through DXVK.
#include "../../xrEngine/stdafx.h"
#include <d3dx9.h>
#include "compat_include/d3dx_compat.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <vector>

extern ID3D11DeviceContext* g_dxvk_immediate_context;

namespace
{
    struct DdsInfo
    {
        UINT width = 0;
        UINT height = 0;
        UINT depth = 1;
        UINT mip_count = 1;
        UINT array_size = 1;
        UINT misc_flags = 0;
        UINT bpp = 0;
        UINT pf_flags = 0;
        UINT fourcc = 0;
        UINT rgb_bit_count = 0;
        UINT rmask = 0, gmask = 0, bmask = 0, amask = 0;
        DXGI_FORMAT format = DXGI_FORMAT_UNKNOWN;
        bool is_cube = false;
        bool has_dx10_header = false;
        size_t data_offset = 128;
        D3D11_RESOURCE_DIMENSION resource_dimension = D3D11_RESOURCE_DIMENSION_TEXTURE2D;
    };

    static UINT rd_u32(const unsigned char* p)
    {
        UINT v;
        memcpy(&v, p, 4);
        return v;
    }
    static UINT rd_u16(const unsigned char* p)
    {
        UINT v;
        USHORT s;
        memcpy(&s, p, 2);
        v = s;
        return v;
    }

    static UINT fourcc(char a, char b, char c, char d)
    {
        return (UINT)(unsigned char)a | ((UINT)(unsigned char)b << 8) |
               ((UINT)(unsigned char)c << 16) | ((UINT)(unsigned char)d << 24);
    }

    static bool is_bc_format(DXGI_FORMAT f)
    {
        switch (f)
        {
        case DXGI_FORMAT_BC1_TYPELESS:
        case DXGI_FORMAT_BC1_UNORM:
        case DXGI_FORMAT_BC1_UNORM_SRGB:
        case DXGI_FORMAT_BC2_TYPELESS:
        case DXGI_FORMAT_BC2_UNORM:
        case DXGI_FORMAT_BC2_UNORM_SRGB:
        case DXGI_FORMAT_BC3_TYPELESS:
        case DXGI_FORMAT_BC3_UNORM:
        case DXGI_FORMAT_BC3_UNORM_SRGB:
        case DXGI_FORMAT_BC4_TYPELESS:
        case DXGI_FORMAT_BC4_UNORM:
        case DXGI_FORMAT_BC4_SNORM:
        case DXGI_FORMAT_BC5_TYPELESS:
        case DXGI_FORMAT_BC5_UNORM:
        case DXGI_FORMAT_BC5_SNORM:
        case DXGI_FORMAT_BC6H_TYPELESS:
        case DXGI_FORMAT_BC6H_UF16:
        case DXGI_FORMAT_BC6H_SF16:
        case DXGI_FORMAT_BC7_TYPELESS:
        case DXGI_FORMAT_BC7_UNORM:
        case DXGI_FORMAT_BC7_UNORM_SRGB:
            return true;
        default:
            return false;
        }
    }

    static UINT bc_block_bytes(DXGI_FORMAT f)
    {
        switch (f)
        {
        case DXGI_FORMAT_BC1_TYPELESS:
        case DXGI_FORMAT_BC1_UNORM:
        case DXGI_FORMAT_BC1_UNORM_SRGB:
        case DXGI_FORMAT_BC4_TYPELESS:
        case DXGI_FORMAT_BC4_UNORM:
        case DXGI_FORMAT_BC4_SNORM:
            return 8;
        default:
            return 16;
        }
    }

    static UINT bytes_per_pixel(DXGI_FORMAT f)
    {
        switch (f)
        {
        case DXGI_FORMAT_R32G32B32A32_TYPELESS:
        case DXGI_FORMAT_R32G32B32A32_FLOAT:
        case DXGI_FORMAT_R32G32B32A32_UINT:
        case DXGI_FORMAT_R32G32B32A32_SINT:
            return 16;
        case DXGI_FORMAT_R16G16B16A16_TYPELESS:
        case DXGI_FORMAT_R16G16B16A16_FLOAT:
        case DXGI_FORMAT_R16G16B16A16_UNORM:
        case DXGI_FORMAT_R16G16B16A16_UINT:
        case DXGI_FORMAT_R16G16B16A16_SNORM:
        case DXGI_FORMAT_R16G16B16A16_SINT:
        case DXGI_FORMAT_R32G32_TYPELESS:
        case DXGI_FORMAT_R32G32_FLOAT:
        case DXGI_FORMAT_R32G32_UINT:
        case DXGI_FORMAT_R32G32_SINT:
            return 8;
        case DXGI_FORMAT_R32G32B32_TYPELESS:
        case DXGI_FORMAT_R32G32B32_FLOAT:
        case DXGI_FORMAT_R32G32B32_UINT:
        case DXGI_FORMAT_R32G32B32_SINT:
            return 12;
        case DXGI_FORMAT_R8G8B8A8_TYPELESS:
        case DXGI_FORMAT_R8G8B8A8_UNORM:
        case DXGI_FORMAT_R8G8B8A8_UNORM_SRGB:
        case DXGI_FORMAT_R8G8B8A8_UINT:
        case DXGI_FORMAT_R8G8B8A8_SNORM:
        case DXGI_FORMAT_R8G8B8A8_SINT:
        case DXGI_FORMAT_B8G8R8A8_UNORM:
        case DXGI_FORMAT_B8G8R8X8_UNORM:
        case DXGI_FORMAT_B8G8R8A8_UNORM_SRGB:
        case DXGI_FORMAT_B8G8R8X8_UNORM_SRGB:
        case DXGI_FORMAT_R16G16_TYPELESS:
        case DXGI_FORMAT_R16G16_FLOAT:
        case DXGI_FORMAT_R16G16_UNORM:
        case DXGI_FORMAT_R16G16_UINT:
        case DXGI_FORMAT_R16G16_SNORM:
        case DXGI_FORMAT_R16G16_SINT:
        case DXGI_FORMAT_R32_TYPELESS:
        case DXGI_FORMAT_D32_FLOAT:
        case DXGI_FORMAT_R32_FLOAT:
        case DXGI_FORMAT_R32_UINT:
        case DXGI_FORMAT_R32_SINT:
            return 4;
        case DXGI_FORMAT_R16_TYPELESS:
        case DXGI_FORMAT_R16_FLOAT:
        case DXGI_FORMAT_D16_UNORM:
        case DXGI_FORMAT_R16_UNORM:
        case DXGI_FORMAT_R16_UINT:
        case DXGI_FORMAT_R16_SNORM:
        case DXGI_FORMAT_R16_SINT:
            return 2;
        case DXGI_FORMAT_R8_TYPELESS:
        case DXGI_FORMAT_R8_UNORM:
        case DXGI_FORMAT_R8_UINT:
        case DXGI_FORMAT_R8_SNORM:
        case DXGI_FORMAT_R8_SINT:
        case DXGI_FORMAT_A8_UNORM:
            return 1;
        default:
            return 0;
        }
    }

    static DXGI_FORMAT format_from_masks(DdsInfo& d)
    {
        if (d.pf_flags & 0x2u) // DDPF_ALPHA
        {
            if (d.rgb_bit_count == 8)
            {
                d.format = DXGI_FORMAT_A8_UNORM;
                return d.format;
            }
        }
        if (d.pf_flags & 0x20000u) // DDPF_LUMINANCE
        {
            if (d.rgb_bit_count == 8)
            {
                d.format = DXGI_FORMAT_R8_UNORM;
                return d.format;
            }
        }
        if (d.rgb_bit_count == 32)
        {
            if (d.rmask == 0x000000ffu && d.gmask == 0x0000ff00u && d.bmask == 0x00ff0000u && (d.amask == 0xff000000u || d.amask == 0))
            {
                d.format = DXGI_FORMAT_R8G8B8A8_UNORM;
                return d.format;
            }
            if (d.rmask == 0x00ff0000u && d.gmask == 0x0000ff00u && d.bmask == 0x000000ffu)
            {
                d.format = (d.amask == 0xff000000u) ? DXGI_FORMAT_B8G8R8A8_UNORM : DXGI_FORMAT_B8G8R8X8_UNORM;
                return d.format;
            }
        }
        return DXGI_FORMAT_UNKNOWN;
    }

    static bool parse_dds(const void* data, size_t size, DdsInfo& d)
    {
        if (!data || size < 128)
            return false;
        const unsigned char* p = (const unsigned char*)data;
        if (memcmp(p, "DDS ", 4) != 0)
            return false;
        UINT header_size = rd_u32(p + 4);
        if (header_size != 124)
            return false;
        d.height = rd_u32(p + 12);
        d.width = rd_u32(p + 16);
        d.depth = rd_u32(p + 24);
        if (d.depth == 0)
            d.depth = 1;
        d.mip_count = rd_u32(p + 28);
        if (d.mip_count == 0)
            d.mip_count = 1;
        d.pf_flags = rd_u32(p + 80);
        d.fourcc = rd_u32(p + 84);
        d.rgb_bit_count = rd_u32(p + 88);
        d.bpp = d.rgb_bit_count;
        d.rmask = rd_u32(p + 92);
        d.gmask = rd_u32(p + 96);
        d.bmask = rd_u32(p + 100);
        d.amask = rd_u32(p + 104);
        UINT caps2 = rd_u32(p + 112);
        d.is_cube = (caps2 & 0x200u) != 0; // DDSCAPS2_CUBEMAP
        d.data_offset = 128;

        if (d.pf_flags & 0x4u) // DDPF_FOURCC
        {
            if (d.fourcc == fourcc('D', 'X', '1', '0'))
            {
                if (size < 148)
                    return false;
                d.has_dx10_header = true;
                d.format = (DXGI_FORMAT)rd_u32(p + 128);
                d.resource_dimension = (D3D11_RESOURCE_DIMENSION)rd_u32(p + 132);
                d.misc_flags = rd_u32(p + 136);
                d.array_size = rd_u32(p + 140);
                if (d.array_size == 0)
                    d.array_size = 1;
                d.data_offset = 148;
                d.is_cube = (d.misc_flags & 0x4u) != 0; // D3D11_RESOURCE_MISC_TEXTURECUBE
                d.bpp = bytes_per_pixel(d.format) * 8;
            }
            else if (d.fourcc == fourcc('D', 'X', 'T', '1'))
            {
                d.format = DXGI_FORMAT_BC1_UNORM;
                d.bpp = 4;
            }
            else if (d.fourcc == fourcc('D', 'X', 'T', '3'))
            {
                d.format = DXGI_FORMAT_BC2_UNORM;
                d.bpp = 8;
            }
            else if (d.fourcc == fourcc('D', 'X', 'T', '5'))
            {
                d.format = DXGI_FORMAT_BC3_UNORM;
                d.bpp = 8;
            }
            else if (d.fourcc == fourcc('A', 'T', 'I', '1') || d.fourcc == fourcc('B', 'C', '4', 'U'))
            {
                d.format = DXGI_FORMAT_BC4_UNORM;
                d.bpp = 4;
            }
            else if (d.fourcc == fourcc('A', 'T', 'I', '2') || d.fourcc == fourcc('B', 'C', '5', 'U'))
            {
                d.format = DXGI_FORMAT_BC5_UNORM;
                d.bpp = 8;
            }
            else if (d.fourcc == fourcc('B', 'C', '4', 'S'))
            {
                d.format = DXGI_FORMAT_BC4_SNORM;
                d.bpp = 4;
            }
            else if (d.fourcc == fourcc('B', 'C', '5', 'S'))
            {
                d.format = DXGI_FORMAT_BC5_SNORM;
                d.bpp = 8;
            }
            else
                return false;
        }
        else
        {
            d.format = format_from_masks(d);
        }
        if (d.width == 0 || d.height == 0 || d.width > 16384 || d.height > 16384)
            return false;
        if (d.format == DXGI_FORMAT_UNKNOWN && d.rgb_bit_count != 24 && d.rgb_bit_count != 32 && d.rgb_bit_count != 16)
            return false;
        return true;
    }

    static UINT mip_level_size(const DdsInfo& d, UINT w, UINT h)
    {
        if (is_bc_format(d.format))
        {
            UINT bw = (w + 3) / 4, bh = (h + 3) / 4;
            return bw * bh * bc_block_bytes(d.format);
        }
        UINT bpp = bytes_per_pixel(d.format);
        if (bpp == 0)
        {
            // unknown legacy format: bytes per pixel from bit count
            bpp = d.rgb_bit_count / 8;
            if (bpp == 0)
                bpp = 4;
        }
        return w * h * bpp;
    }

    static u8 expand_bits(UINT v, UINT mask)
    {
        if (!mask)
            return 255;
        unsigned shift = 0;
        for (UINT t = mask; (t & 1u) == 0; t >>= 1)
            ++shift;
        unsigned bits = 0;
        for (UINT t = mask; t; t >>= 1)
            bits += (t & 1u);
        UINT x = (v & mask) >> shift;
        if (bits >= 8)
            return (u8)(x >> (bits - 8));
        return (u8)((x * 255u) / ((1u << bits) - 1u));
    }

    static void convert_legacy_to_rgba(const DdsInfo& d, const u8* src, u8* dst, UINT w, UINT h)
    {
        if (d.rgb_bit_count == 24)
        {
            for (UINT i = 0; i < w * h; ++i)
            {
                UINT v = (UINT)src[i * 3] | ((UINT)src[i * 3 + 1] << 8) | ((UINT)src[i * 3 + 2] << 16);
                dst[i * 4 + 0] = expand_bits(v, d.rmask ? d.rmask : 0xff0000u);
                dst[i * 4 + 1] = expand_bits(v, d.gmask ? d.gmask : 0x00ff00u);
                dst[i * 4 + 2] = expand_bits(v, d.bmask ? d.bmask : 0x0000ffu);
                dst[i * 4 + 3] = 255;
            }
        }
        else if (d.rgb_bit_count == 32)
        {
            for (UINT i = 0; i < w * h; ++i)
            {
                UINT v;
                memcpy(&v, src + i * 4, 4);
                dst[i * 4 + 0] = expand_bits(v, d.rmask);
                dst[i * 4 + 1] = expand_bits(v, d.gmask);
                dst[i * 4 + 2] = expand_bits(v, d.bmask);
                dst[i * 4 + 3] = d.amask ? expand_bits(v, d.amask) : 255;
            }
        }
        else if (d.rgb_bit_count == 16)
        {
            for (UINT i = 0; i < w * h; ++i)
            {
                UINT v = (UINT)src[i * 2] | ((UINT)src[i * 2 + 1] << 8);
                dst[i * 4 + 0] = expand_bits(v, d.rmask);
                dst[i * 4 + 1] = expand_bits(v, d.gmask);
                dst[i * 4 + 2] = expand_bits(v, d.bmask);
                dst[i * 4 + 3] = d.amask ? expand_bits(v, d.amask) : 255;
            }
        }
    }

} // namespace

// ---------------------------------------------------------------------------
// D3DX11 texture loading
// ---------------------------------------------------------------------------

extern "C" HRESULT WINAPI D3DX11GetImageInfoFromMemory(LPCVOID pSrcData, SIZE_T SrcDataSize,
                                                       ID3DX11ThreadPump* pPump, D3DX11_IMAGE_INFO* pSrcInfo, HRESULT* pHResult)
{
    (void)pPump;
    if (pHResult)
        *pHResult = E_FAIL;
    if (!pSrcInfo || !pSrcData)
        return E_INVALIDARG;
    memset(pSrcInfo, 0, sizeof(*pSrcInfo));
    DdsInfo d;
    if (!parse_dds(pSrcData, SrcDataSize, d))
    {
        fprintf(stderr, "[D3DX11] unsupported or invalid image data (%zu bytes)\n", (size_t)SrcDataSize);
        return E_FAIL;
    }
    pSrcInfo->Width = d.width;
    pSrcInfo->Height = d.height;
    pSrcInfo->Depth = d.depth;
    pSrcInfo->ArraySize = d.array_size;
    pSrcInfo->MipLevels = d.mip_count;
    pSrcInfo->MiscFlags = d.is_cube ? D3D11_RESOURCE_MISC_TEXTURECUBE : 0;
    pSrcInfo->Format = d.format;
    pSrcInfo->ResourceDimension = D3D11_RESOURCE_DIMENSION_TEXTURE2D;
    pSrcInfo->ImageFileFormat = D3DX11_IFF_DDS;
    if (pHResult)
        *pHResult = S_OK;
    return S_OK;
}

extern "C" HRESULT WINAPI D3DX10GetImageInfoFromMemory(LPCVOID pSrcData, SIZE_T SrcDataSize,
                                                       ID3DX10ThreadPump* pPump, D3DX10_IMAGE_INFO* pSrcInfo, HRESULT* pHResult)
{
    return D3DX11GetImageInfoFromMemory(pSrcData, SrcDataSize, pPump, pSrcInfo, pHResult);
}

extern "C" HRESULT WINAPI D3DX11CreateTextureFromMemory(ID3D11Device* pDevice, LPCVOID pSrcData,
                                                        SIZE_T SrcDataSize, D3DX11_IMAGE_LOAD_INFO* pLoadInfo, ID3DX11ThreadPump* pPump,
                                                        ID3D11Resource** ppTexture, HRESULT* pHResult)
{
    (void)pPump;
    if (pHResult)
        *pHResult = E_FAIL;
    if (!pDevice || !pSrcData || !ppTexture)
        return E_INVALIDARG;
    *ppTexture = nullptr;

    DdsInfo d;
    if (!parse_dds(pSrcData, SrcDataSize, d))
    {
        fprintf(stderr, "[D3DX11] failed to parse DDS for texture creation (%zu bytes)\n", (size_t)SrcDataSize);
        return E_FAIL;
    }

    UINT first_mip = (pLoadInfo && pLoadInfo->FirstMipLevel != D3DX11_DEFAULT) ? pLoadInfo->FirstMipLevel : 0;
    UINT mip_count = (pLoadInfo && pLoadInfo->MipLevels != D3DX11_DEFAULT) ? pLoadInfo->MipLevels : d.mip_count;
    if (first_mip >= d.mip_count)
        first_mip = d.mip_count - 1;
    if (mip_count == 0 || first_mip + mip_count > d.mip_count)
        mip_count = d.mip_count - first_mip;
    if (mip_count == 0)
        mip_count = 1;

    D3D11_USAGE usage = D3D11_USAGE_IMMUTABLE;
    UINT bind_flags = D3D11_BIND_SHADER_RESOURCE;
    UINT cpu_flags = 0;
    if (pLoadInfo)
    {
        if (pLoadInfo->Usage != (D3D11_USAGE)D3DX11_DEFAULT)
            usage = pLoadInfo->Usage;
        if (pLoadInfo->BindFlags != D3DX11_DEFAULT)
            bind_flags = pLoadInfo->BindFlags;
        if (pLoadInfo->CpuAccessFlags != D3DX11_DEFAULT)
            cpu_flags = pLoadInfo->CpuAccessFlags;
    }

    UINT slices = d.is_cube ? std::max<UINT>(d.array_size * 6, 6) : std::max<UINT>(d.array_size, 1);
    UINT mip_width = std::max<UINT>(1, d.width >> first_mip);
    UINT mip_height = std::max<UINT>(1, d.height >> first_mip);

    // Offsets of each mip within one array slice.
    std::vector<size_t> mip_offsets(d.mip_count, 0);
    std::vector<UINT> mip_sizes(d.mip_count, 0);
    size_t slice_size = 0;
    {
        UINT w = d.width, h = d.height;
        for (UINT m = 0; m < d.mip_count; ++m)
        {
            mip_offsets[m] = slice_size;
            mip_sizes[m] = mip_level_size(d, w, h);
            slice_size += mip_sizes[m];
            w = std::max<UINT>(1, w >> 1);
            h = std::max<UINT>(1, h >> 1);
        }
    }
    if (d.data_offset + slice_size * slices > SrcDataSize)
    {
        fprintf(stderr, "[D3DX11] DDS data truncated: need %zu, have %zu\n",
                d.data_offset + slice_size * slices, (size_t)SrcDataSize);
        return E_FAIL;
    }

    bool convert = (d.format == DXGI_FORMAT_UNKNOWN);
    DXGI_FORMAT out_format = convert ? DXGI_FORMAT_R8G8B8A8_UNORM : d.format;
    if (d.has_dx10_header)
        out_format = d.format;

    D3D11_TEXTURE2D_DESC desc = {};
    desc.Width = mip_width;
    desc.Height = mip_height;
    desc.MipLevels = mip_count;
    desc.ArraySize = slices;
    desc.Format = out_format;
    desc.SampleDesc.Count = 1;
    desc.SampleDesc.Quality = 0;
    desc.Usage = usage;
    desc.BindFlags = bind_flags;
    desc.CPUAccessFlags = cpu_flags;
    desc.MiscFlags = d.is_cube ? D3D11_RESOURCE_MISC_TEXTURECUBE : 0;
    if (d.resource_dimension != D3D11_RESOURCE_DIMENSION_TEXTURE2D)
        desc.MiscFlags = d.is_cube ? D3D11_RESOURCE_MISC_TEXTURECUBE : 0;

    const unsigned char* base = (const unsigned char*)pSrcData + d.data_offset;
    std::vector<D3D11_SUBRESOURCE_DATA> subres;
    std::vector<std::vector<unsigned char>> converted;
    std::vector<unsigned char> staging_data;

    if (usage != D3D11_USAGE_STAGING)
    {
        subres.resize((size_t)slices * mip_count);
        if (convert)
            converted.resize((size_t)slices * mip_count);
        for (UINT s = 0; s < slices; ++s)
        {
            for (UINT m = 0; m < mip_count; ++m)
            {
                UINT src_mip = first_mip + m;
                const unsigned char* src = base + (size_t)s * slice_size + mip_offsets[src_mip];
                UINT mw = std::max<UINT>(1, d.width >> src_mip);
                UINT mh = std::max<UINT>(1, d.height >> src_mip);
                size_t index = (size_t)s * mip_count + m;
                D3D11_SUBRESOURCE_DATA& sd = subres[index];
                memset(&sd, 0, sizeof(sd));
                if (convert)
                {
                    converted[index].resize((size_t)mw * mh * 4);
                    convert_legacy_to_rgba(d, src, converted[index].data(), mw, mh);
                    sd.pSysMem = converted[index].data();
                    sd.SysMemPitch = mw * 4;
                    sd.SysMemSlicePitch = mw * mh * 4;
                }
                else
                {
                    sd.pSysMem = src;
                    if (is_bc_format(out_format))
                        sd.SysMemPitch = std::max<UINT>(1, (mw + 3) / 4) * bc_block_bytes(out_format);
                    else
                    {
                        UINT bpp = bytes_per_pixel(out_format);
                        if (bpp == 0)
                            bpp = std::max<UINT>(1, d.bpp / 8);
                        sd.SysMemPitch = mw * bpp;
                    }
                    sd.SysMemSlicePitch = mip_sizes[src_mip];
                }
            }
        }
    }

    ID3D11Texture2D* texture = nullptr;
    HRESULT hr = pDevice->CreateTexture2D(&desc, subres.empty() ? nullptr : subres.data(), &texture);
    if (FAILED(hr) || !texture)
    {
        fprintf(stderr, "[D3DX11] CreateTexture2D failed hr=0x%08x %ux%u fmt=%d mips=%u slices=%u usage=%d bind=0x%x\n",
                (unsigned)hr, desc.Width, desc.Height, (int)desc.Format, desc.MipLevels, desc.ArraySize, (int)desc.Usage, desc.BindFlags);
        if (texture)
            texture->Release();
        return FAILED(hr) ? hr : E_FAIL;
    }

    if (usage == D3D11_USAGE_STAGING && g_dxvk_immediate_context)
    {
        // CreateTexture2D does not accept initial data for staging textures.
        for (UINT s = 0; s < slices; ++s)
        {
            for (UINT m = 0; m < mip_count; ++m)
            {
                UINT src_mip = first_mip + m;
                const unsigned char* src = base + (size_t)s * slice_size + mip_offsets[src_mip];
                UINT mw = std::max<UINT>(1, d.width >> src_mip);
                UINT mh = std::max<UINT>(1, d.height >> src_mip);
                D3D11_SUBRESOURCE_DATA sd = {};
                std::vector<unsigned char> tmp;
                if (convert)
                {
                    tmp.resize((size_t)mw * mh * 4);
                    convert_legacy_to_rgba(d, src, tmp.data(), mw, mh);
                    sd.pSysMem = tmp.data();
                    sd.SysMemPitch = mw * 4;
                }
                else
                {
                    sd.pSysMem = src;
                    if (is_bc_format(out_format))
                        sd.SysMemPitch = std::max<UINT>(1, (mw + 3) / 4) * bc_block_bytes(out_format);
                    else
                    {
                        UINT bpp = bytes_per_pixel(out_format);
                        if (bpp == 0)
                            bpp = std::max<UINT>(1, d.bpp / 8);
                        sd.SysMemPitch = mw * bpp;
                    }
                }
                const unsigned char* srcRow = (const unsigned char*)sd.pSysMem;
                D3D11_MAPPED_SUBRESOURCE mapped = {};
                UINT sub = D3D11CalcSubresource(m, s, mip_count);
                HRESULT mhr = g_dxvk_immediate_context->Map(texture, sub, D3D11_MAP_WRITE, 0, &mapped);
                if (SUCCEEDED(mhr))
                {
                    for (UINT y = 0; y < mh; ++y)
                        memcpy((unsigned char*)mapped.pData + (size_t)y * mapped.RowPitch,
                               srcRow + (size_t)y * sd.SysMemPitch, sd.SysMemPitch);
                    g_dxvk_immediate_context->Unmap(texture, sub);
                }
            }
        }
    }

    *ppTexture = texture;
    if (pHResult)
        *pHResult = S_OK;
    return S_OK;
}

extern "C" HRESULT WINAPI D3DX10CreateTextureFromMemory(ID3D11Device* pDevice, LPCVOID pSrcData,
                                                        SIZE_T SrcDataSize, D3DX10_IMAGE_LOAD_INFO* pLoadInfo, ID3DX10ThreadPump* pPump,
                                                        ID3D11Resource** ppTexture, HRESULT* pHResult)
{
    return D3DX11CreateTextureFromMemory(pDevice, pSrcData, SrcDataSize, pLoadInfo, pPump, ppTexture, pHResult);
}

extern "C" HRESULT WINAPI D3DX11FilterTexture(ID3D11DeviceContext* pContext, ID3D11Resource* pTexture,
                                              UINT SrcLevel, UINT MipFilter)
{
    (void)SrcLevel;
    (void)MipFilter;
    if (!pContext || !pTexture)
        return E_INVALIDARG;
    ID3D11ShaderResourceView* srv = nullptr;
    ID3D11Device* device = nullptr;
    pContext->GetDevice(&device);
    if (!device)
        return E_FAIL;
    HRESULT hr = device->CreateShaderResourceView(pTexture, nullptr, &srv);
    device->Release();
    if (SUCCEEDED(hr) && srv)
    {
        pContext->GenerateMips(srv);
        srv->Release();
        return S_OK;
    }
    if (srv)
        srv->Release();
    return hr;
}

extern "C" HRESULT WINAPI D3DX10FilterTexture(ID3D11DeviceContext* pContext, ID3D11Resource* pTexture,
                                              UINT SrcLevel, UINT MipFilter)
{
    return D3DX11FilterTexture(pContext, pTexture, SrcLevel, MipFilter);
}

extern "C" HRESULT WINAPI D3DX11SaveTextureToFileA(ID3D11DeviceContext*, ID3D11Resource*,
                                                   D3DX11_IMAGE_FILE_FORMAT, LPCSTR)
{
    return E_NOTIMPL;
}

extern "C" HRESULT WINAPI D3DX11SaveTextureToFileW(ID3D11DeviceContext*, ID3D11Resource*,
                                                   D3DX11_IMAGE_FILE_FORMAT, LPCWSTR)
{
    return E_NOTIMPL;
}

extern "C" HRESULT WINAPI D3DX10SaveTextureToFile(ID3D11Resource*, D3DX10_IMAGE_FILE_FORMAT, LPCSTR)
{
    return E_NOTIMPL;
}

extern "C" HRESULT WINAPI D3DX11SaveTextureToMemory(ID3D11DeviceContext*, ID3D11Resource*,
                                                    D3DX11_IMAGE_FILE_FORMAT, ID3DBlob** ppDestBlob, UINT)
{
    if (ppDestBlob)
        *ppDestBlob = nullptr;
    return E_NOTIMPL;
}

extern "C" HRESULT WINAPI D3DX10SaveTextureToMemory(ID3D11Resource*, D3DX10_IMAGE_FILE_FORMAT,
                                                    ID3DBlob** ppDestBlob, UINT)
{
    if (ppDestBlob)
        *ppDestBlob = nullptr;
    return E_NOTIMPL;
}

extern "C" HRESULT WINAPI D3DX11LoadTextureFromTexture(ID3D11DeviceContext* pContext, ID3D11Resource* pSrcTexture,
                                                       D3DX11_TEXTURE_LOAD_INFO* pLoadInfo, ID3D11Resource* pDstTexture)
{
    if (!pContext || !pSrcTexture || !pDstTexture)
        return E_INVALIDARG;
    D3D11_RESOURCE_DIMENSION src_type = D3D11_RESOURCE_DIMENSION_UNKNOWN;
    D3D11_RESOURCE_DIMENSION dst_type = D3D11_RESOURCE_DIMENSION_UNKNOWN;
    pSrcTexture->GetType(&src_type);
    pDstTexture->GetType(&dst_type);
    if (src_type != D3D11_RESOURCE_DIMENSION_TEXTURE2D || dst_type != D3D11_RESOURCE_DIMENSION_TEXTURE2D)
        return E_NOTIMPL;
    ID3D11Texture2D* src_tex = nullptr;
    ID3D11Texture2D* dst_tex = nullptr;
    if (FAILED(pSrcTexture->QueryInterface(__uuidof(ID3D11Texture2D), (void**)&src_tex)) || !src_tex)
        return E_FAIL;
    if (FAILED(pDstTexture->QueryInterface(__uuidof(ID3D11Texture2D), (void**)&dst_tex)) || !dst_tex)
    {
        src_tex->Release();
        return E_FAIL;
    }
    D3D11_TEXTURE2D_DESC sd = {}, dd = {};
    src_tex->GetDesc(&sd);
    dst_tex->GetDesc(&dd);
    UINT src_first = pLoadInfo ? pLoadInfo->SrcFirstMip : 0;
    UINT dst_first = pLoadInfo ? pLoadInfo->DstFirstMip : 0;
    UINT num = (pLoadInfo && pLoadInfo->NumMips != D3DX11_DEFAULT) ? pLoadInfo->NumMips : std::min(sd.MipLevels - src_first, dd.MipLevels - dst_first);
    if (sd.Width != dd.Width || sd.Height != dd.Height)
    {
        // Different sizes: only the first mip can be copied one-to-one; bail out cleanly.
        num = std::min<UINT>(num, 1);
    }
    for (UINT s = 0; s < std::min(sd.ArraySize, dd.ArraySize); ++s)
    {
        for (UINT m = 0; m < num && src_first + m < sd.MipLevels && dst_first + m < dd.MipLevels; ++m)
        {
            UINT si = D3D11CalcSubresource(src_first + m, s, sd.MipLevels);
            UINT di = D3D11CalcSubresource(dst_first + m, s, dd.MipLevels);
            UINT sw = std::max<UINT>(1, sd.Width >> (src_first + m));
            UINT sh = std::max<UINT>(1, sd.Height >> (src_first + m));
            UINT dw = std::max<UINT>(1, dd.Width >> (dst_first + m));
            UINT dh = std::max<UINT>(1, dd.Height >> (dst_first + m));
            if (sw == dw && sh == dh)
                pContext->CopySubresourceRegion(dst_tex, di, 0, 0, 0, src_tex, si, nullptr);
        }
    }
    src_tex->Release();
    dst_tex->Release();
    return S_OK;
}

extern "C" HRESULT WINAPI D3DX10LoadTextureFromTexture(ID3D11Resource*, D3DX10_TEXTURE_LOAD_INFO*, ID3D11Resource*)
{
    return E_NOTIMPL;
}

extern "C" HRESULT WINAPI D3DX11CreateShaderResourceViewFromMemory(ID3D11Device* pDevice, LPCVOID pSrcData,
                                                                   SIZE_T SrcDataSize, D3DX11_IMAGE_LOAD_INFO* pLoadInfo, ID3DX11ThreadPump* pPump,
                                                                   ID3D11ShaderResourceView** ppSRV, HRESULT* pHResult)
{
    if (!pDevice || !ppSRV)
        return E_INVALIDARG;
    *ppSRV = nullptr;
    ID3D11Resource* res = nullptr;
    HRESULT hr = D3DX11CreateTextureFromMemory(pDevice, pSrcData, SrcDataSize, pLoadInfo, pPump, &res, pHResult);
    if (FAILED(hr) || !res)
        return hr;
    hr = pDevice->CreateShaderResourceView(res, nullptr, ppSRV);
    res->Release();
    return hr;
}

// ---------------------------------------------------------------------------
// D3DX9 math / vertex declaration helpers required by the R4 renderer
// ---------------------------------------------------------------------------
D3DXMATRIX* WINAPI D3DXMatrixInverse(D3DXMATRIX* pOut, FLOAT* pDeterminant, const D3DXMATRIX* pM)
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

D3DXMATRIX* WINAPI D3DXMatrixScaling(D3DXMATRIX* pOut, FLOAT sx, FLOAT sy, FLOAT sz)
{
    memset(pOut, 0, sizeof(*pOut));
    pOut->_11 = sx;
    pOut->_22 = sy;
    pOut->_33 = sz;
    pOut->_44 = 1.f;
    return pOut;
}

D3DXMATRIX* WINAPI D3DXMatrixTranslation(D3DXMATRIX* pOut, FLOAT x, FLOAT y, FLOAT z)
{
    memset(pOut, 0, sizeof(*pOut));
    pOut->_11 = pOut->_22 = pOut->_33 = pOut->_44 = 1.f;
    pOut->_41 = x;
    pOut->_42 = y;
    pOut->_43 = z;
    return pOut;
}

D3DXMATRIX* WINAPI D3DXMatrixTranspose(D3DXMATRIX* pOut, const D3DXMATRIX* pM)
{
    D3DXMATRIX t = *pM;
    for (int r = 0; r < 4; ++r)
        for (int c = 0; c < 4; ++c)
            pOut->m[r][c] = t.m[c][r];
    return pOut;
}

D3DXMATRIX* WINAPI D3DXMatrixMultiply(D3DXMATRIX* pOut, const D3DXMATRIX* pM1, const D3DXMATRIX* pM2)
{
    D3DXMATRIX r;
    for (int i = 0; i < 4; ++i)
        for (int j = 0; j < 4; ++j)
        {
            float v = 0.f;
            for (int k = 0; k < 4; ++k)
                v += pM1->m[i][k] * pM2->m[k][j];
            r.m[i][j] = v;
        }
    *pOut = r;
    return pOut;
}

D3DXMATRIX* WINAPI D3DXMatrixOrthoOffCenterLH(D3DXMATRIX* pOut, FLOAT l, FLOAT r, FLOAT b, FLOAT t, FLOAT zn, FLOAT zf)
{
    memset(pOut, 0, sizeof(*pOut));
    pOut->_11 = 2.f / (r - l);
    pOut->_22 = 2.f / (t - b);
    pOut->_33 = 1.f / (zf - zn);
    pOut->_41 = (l + r) / (l - r);
    pOut->_42 = (t + b) / (b - t);
    pOut->_43 = zn / (zn - zf);
    pOut->_44 = 1.f;
    return pOut;
}

D3DXVECTOR4* WINAPI D3DXVec3Transform(D3DXVECTOR4* pOut, const D3DXVECTOR3* pV, const D3DXMATRIX* pM)
{
    float x = pV->x, y = pV->y, z = pV->z;
    pOut->x = x * pM->_11 + y * pM->_21 + z * pM->_31 + pM->_41;
    pOut->y = x * pM->_12 + y * pM->_22 + z * pM->_32 + pM->_42;
    pOut->z = x * pM->_13 + y * pM->_23 + z * pM->_33 + pM->_43;
    pOut->w = x * pM->_14 + y * pM->_24 + z * pM->_34 + pM->_44;
    return pOut;
}

D3DXPLANE* WINAPI D3DXPlaneNormalize(D3DXPLANE* pOut, const D3DXPLANE* pP)
{
    float len = sqrtf(pP->a * pP->a + pP->b * pP->b + pP->c * pP->c);
    if (len > 1e-20f)
    {
        float inv = 1.f / len;
        pOut->a = pP->a * inv;
        pOut->b = pP->b * inv;
        pOut->c = pP->c * inv;
        pOut->d = pP->d * inv;
    }
    else
    {
        pOut->a = pOut->b = pOut->c = pOut->d = 0.f;
    }
    return pOut;
}

D3DXPLANE* WINAPI D3DXPlaneTransform(D3DXPLANE* pOut, const D3DXPLANE* pPlane, const D3DXMATRIX* pM)
{
    float a = pPlane->a, b = pPlane->b, c = pPlane->c, d = pPlane->d;
    pOut->a = a * pM->_11 + b * pM->_21 + c * pM->_31 + d * pM->_41;
    pOut->b = a * pM->_12 + b * pM->_22 + c * pM->_32 + d * pM->_42;
    pOut->c = a * pM->_13 + b * pM->_23 + c * pM->_33 + d * pM->_43;
    pOut->d = a * pM->_14 + b * pM->_24 + c * pM->_34 + d * pM->_44;
    return pOut;
}

D3DXFLOAT16* WINAPI D3DXFloat32To16Array(D3DXFLOAT16* pOut, const FLOAT* pIn, UINT n)
{
    for (UINT i = 0; i < n; ++i)
    {
        UINT bits;
        memcpy(&bits, &pIn[i], 4);
        UINT sign = (bits >> 16) & 0x8000u;
        int exp = (int)((bits >> 23) & 0xffu) - 127 + 15;
        UINT mant = bits & 0x7fffffu;
        unsigned short h;
        if (exp <= 0)
        {
            if (exp < -10)
                h = (unsigned short)sign;
            else
            {
                mant |= 0x800000u;
                unsigned shift = (unsigned)(14 - exp);
                h = (unsigned short)(sign | (mant >> shift));
            }
        }
        else if (exp >= 31)
            h = (unsigned short)(sign | 0x7c00u);
        else
            h = (unsigned short)(sign | ((UINT)exp << 10) | (mant >> 13));
        pOut[i].value = h;
    }
    return pOut;
}

FLOAT* WINAPI D3DXFloat16To32Array(FLOAT* pOut, const D3DXFLOAT16* pIn, UINT n)
{
    for (UINT i = 0; i < n; ++i)
    {
        unsigned short h = pIn[i].value;
        UINT sign = (UINT)(h & 0x8000u) << 16;
        UINT exp = (h >> 10) & 0x1fu;
        UINT mant = h & 0x3ffu;
        UINT bits;
        if (exp == 0)
        {
            if (mant == 0)
                bits = sign;
            else
            {
                exp = 1;
                while ((mant & 0x400u) == 0)
                {
                    mant <<= 1;
                    --exp;
                }
                mant &= 0x3ffu;
                bits = sign | ((exp + 127 - 15) << 23) | (mant << 13);
            }
        }
        else if (exp == 31)
            bits = sign | 0x7f800000u | (mant << 13);
        else
            bits = sign | ((exp + 127 - 15) << 23) | (mant << 13);
        memcpy(&pOut[i], &bits, 4);
    }
    return pOut;
}

UINT WINAPI D3DXGetDeclLength(const D3DVERTEXELEMENT9* decl)
{
    UINT n = 0;
    if (!decl)
        return 0;
    while (decl[n].Stream != 0xff)
        ++n;
    return n;
}

UINT WINAPI D3DXGetDeclVertexSize(const D3DVERTEXELEMENT9* decl, DWORD stream_idx)
{
    UINT max_end = 0;
    if (!decl)
        return 0;
    for (UINT i = 0; decl[i].Stream != 0xff; ++i)
    {
        if (decl[i].Stream != stream_idx)
            continue;
        UINT sz = 0;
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
        if (decl[i].Offset + sz > max_end)
            max_end = decl[i].Offset + sz;
    }
    return max_end;
}

UINT WINAPI D3DXGetFVFVertexSize(DWORD fvf)
{
    UINT size = 0;
    DWORD pos = fvf & D3DFVF_POSITION_MASK;
    switch (pos)
    {
    case D3DFVF_XYZ:
        size += 12;
        break;
    case D3DFVF_XYZRHW:
        size += 16;
        break;
    case D3DFVF_XYZB1:
        size += 16;
        break;
    case D3DFVF_XYZB2:
        size += 20;
        break;
    case D3DFVF_XYZB3:
        size += 24;
        break;
    case D3DFVF_XYZB4:
        size += 28;
        break;
    case D3DFVF_XYZB5:
        size += 32;
        break;
    case D3DFVF_XYZW:
        size += 16;
        break;
    default:
        break;
    }
    if (fvf & D3DFVF_NORMAL)
        size += 12;
    if (fvf & D3DFVF_PSIZE)
        size += 4;
    if (fvf & D3DFVF_DIFFUSE)
        size += 4;
    if (fvf & D3DFVF_SPECULAR)
        size += 4;
    UINT num_tex = (fvf & D3DFVF_TEXCOUNT_MASK) >> D3DFVF_TEXCOUNT_SHIFT;
    for (UINT i = 0; i < num_tex; ++i)
    {
        UINT fmt = (fvf >> (16 + i * 2)) & 0x3;
        UINT dim = 2;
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

HRESULT WINAPI D3DXDeclaratorFromFVF(DWORD fvf, D3DVERTEXELEMENT9 out[MAX_FVF_DECL_SIZE])
{
    if (!out)
        return E_INVALIDARG;
    UINT n = 0;
    auto put = [&](WORD offset, BYTE type, BYTE usage, BYTE usage_index)
    {
        out[n].Stream = 0;
        out[n].Offset = offset;
        out[n].Type = type;
        out[n].Method = D3DDECLMETHOD_DEFAULT;
        out[n].Usage = usage;
        out[n].UsageIndex = usage_index;
        ++n;
    };
    WORD offset = 0;
    DWORD pos = fvf & D3DFVF_POSITION_MASK;
    BYTE pos_type = D3DDECLTYPE_FLOAT3;
    BYTE pos_usage = D3DDECLUSAGE_POSITION;
    WORD pos_size = 12;
    switch (pos)
    {
    case D3DFVF_XYZ:
        pos_type = D3DDECLTYPE_FLOAT3;
        pos_usage = D3DDECLUSAGE_POSITION;
        pos_size = 12;
        break;
    case D3DFVF_XYZRHW:
        pos_type = D3DDECLTYPE_FLOAT4;
        pos_usage = D3DDECLUSAGE_POSITIONT;
        pos_size = 16;
        break;
    case D3DFVF_XYZB1:
        pos_type = D3DDECLTYPE_FLOAT4;
        pos_usage = D3DDECLUSAGE_POSITION;
        pos_size = 16;
        break;
    case D3DFVF_XYZB2:
        pos_type = D3DDECLTYPE_FLOAT4;
        pos_usage = D3DDECLUSAGE_POSITION;
        pos_size = 20;
        break;
    case D3DFVF_XYZB3:
        pos_size = 24;
        break;
    case D3DFVF_XYZB4:
        pos_size = 28;
        break;
    case D3DFVF_XYZB5:
        pos_size = 32;
        break;
    case D3DFVF_XYZW:
        pos_type = D3DDECLTYPE_FLOAT4;
        pos_usage = D3DDECLUSAGE_POSITION;
        pos_size = 16;
        break;
    default:
        break;
    }
    put(offset, pos_type, pos_usage, 0);
    offset += pos_size;
    if (fvf & D3DFVF_NORMAL)
    {
        put(offset, D3DDECLTYPE_FLOAT3, D3DDECLUSAGE_NORMAL, 0);
        offset += 12;
    }
    if (fvf & D3DFVF_PSIZE)
    {
        put(offset, D3DDECLTYPE_FLOAT1, D3DDECLUSAGE_PSIZE, 0);
        offset += 4;
    }
    if (fvf & D3DFVF_DIFFUSE)
    {
        put(offset, D3DDECLTYPE_D3DCOLOR, D3DDECLUSAGE_COLOR, 0);
        offset += 4;
    }
    if (fvf & D3DFVF_SPECULAR)
    {
        put(offset, D3DDECLTYPE_D3DCOLOR, D3DDECLUSAGE_COLOR, 1);
        offset += 4;
    }
    UINT num_tex = (fvf & D3DFVF_TEXCOUNT_MASK) >> D3DFVF_TEXCOUNT_SHIFT;
    for (UINT i = 0; i < num_tex; ++i)
    {
        UINT fmt = (fvf >> (16 + i * 2)) & 0x3;
        BYTE type = D3DDECLTYPE_FLOAT2;
        WORD sz = 8;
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
        put(offset, type, D3DDECLUSAGE_TEXCOORD, (BYTE)i);
        offset += sz;
    }
    out[n].Stream = 0xff;
    out[n].Offset = 0;
    out[n].Type = D3DDECLTYPE_UNUSED;
    out[n].Method = 0;
    out[n].Usage = 0;
    out[n].UsageIndex = 0;
    return S_OK;
}

// ELF symbol interposition: functions declared without extern "C" have C++
// linkage; keep C symbols above in extern "C" block. The math helpers above are
// defined with the same linkage as the MinGW headers declare them.
