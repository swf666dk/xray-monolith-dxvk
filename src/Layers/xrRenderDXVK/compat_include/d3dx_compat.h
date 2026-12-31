// Minimal D3DX10/D3DX11 compatibility surface for the Linux DXVK renderer.
// The real D3DX libraries are Windows-only; our implementation lives in
// src/Layers/xrRenderDXVK/dxvk_d3dx.cpp and is backed by DXVK D3D11.
#pragma once
#ifndef XR_D3DX_COMPAT_H
#define XR_D3DX_COMPAT_H

#include <d3d11.h>
#include <dxgi.h>
#include <stddef.h>

#ifndef D3DX11_DEFAULT
#define D3DX11_DEFAULT ((UINT) - 1)
#endif
#ifndef D3DX10_DEFAULT
#define D3DX10_DEFAULT ((UINT) - 1)
#endif
#define D3DX11_FROM_FILE ((UINT) - 3)
#ifndef DXGI_FORMAT_FROM_FILE
#define DXGI_FORMAT_FROM_FILE ((DXGI_FORMAT) - 3)
#endif

struct ID3DX11ThreadPump;
typedef ID3DX11ThreadPump ID3DX10ThreadPump;

typedef enum D3DX11_IMAGE_FILE_FORMAT
{
    D3DX11_IFF_BMP = 0,
    D3DX11_IFF_JPG = 1,
    D3DX11_IFF_PNG = 3,
    D3DX11_IFF_DDS = 4,
    D3DX11_IFF_TIFF = 10,
    D3DX11_IFF_GIF = 11,
    D3DX11_IFF_WMP = 12,
    D3DX11_IFF_FORCE_DWORD = 0x7fffffff
} D3DX11_IMAGE_FILE_FORMAT;

typedef enum D3DX10_IMAGE_FILE_FORMAT
{
    D3DX10_IFF_BMP = 0,
    D3DX10_IFF_JPG = 1,
    D3DX10_IFF_PNG = 3,
    D3DX10_IFF_DDS = 4,
    D3DX10_IFF_TIFF = 10,
    D3DX10_IFF_GIF = 11,
    D3DX10_IFF_WMP = 12,
    D3DX10_IFF_FORCE_DWORD = 0x7fffffff
} D3DX10_IMAGE_FILE_FORMAT;

typedef enum D3DX11_FILTER_FLAG
{
    D3DX11_FILTER_NONE = (1 << 0),
    D3DX11_FILTER_POINT = (2 << 0),
    D3DX11_FILTER_LINEAR = (3 << 0),
    D3DX11_FILTER_TRIANGLE = (4 << 0),
    D3DX11_FILTER_BOX = (5 << 0),
    D3DX11_FILTER_MIRROR_U = (1 << 16),
    D3DX11_FILTER_MIRROR_V = (2 << 16),
    D3DX11_FILTER_MIRROR_W = (4 << 16),
    D3DX11_FILTER_MIRROR = (7 << 16),
    D3DX11_FILTER_DITHER = (1 << 19),
    D3DX11_FILTER_DITHER_DIFFUSION = (2 << 19),
    D3DX11_FILTER_SRGB_IN = (1 << 21),
    D3DX11_FILTER_SRGB_OUT = (2 << 21),
    D3DX11_FILTER_SRGB = (3 << 21)
} D3DX11_FILTER_FLAG;

typedef enum D3DX10_FILTER_FLAG
{
    D3DX10_FILTER_NONE = (1 << 0),
    D3DX10_FILTER_POINT = (2 << 0),
    D3DX10_FILTER_LINEAR = (3 << 0),
    D3DX10_FILTER_TRIANGLE = (4 << 0),
    D3DX10_FILTER_BOX = (5 << 0),
    D3DX10_FILTER_MIRROR_U = (1 << 16),
    D3DX10_FILTER_MIRROR_V = (2 << 16),
    D3DX10_FILTER_MIRROR_W = (4 << 16),
    D3DX10_FILTER_MIRROR = (7 << 16),
    D3DX10_FILTER_DITHER = (1 << 19),
    D3DX10_FILTER_DITHER_DIFFUSION = (2 << 19),
    D3DX10_FILTER_SRGB_IN = (1 << 21),
    D3DX10_FILTER_SRGB_OUT = (2 << 21),
    D3DX10_FILTER_SRGB = (3 << 21)
} D3DX10_FILTER_FLAG;

typedef struct D3DX11_IMAGE_INFO
{
    UINT Width;
    UINT Height;
    UINT Depth;
    UINT ArraySize;
    UINT MipLevels;
    UINT MiscFlags;
    DXGI_FORMAT Format;
    D3D11_RESOURCE_DIMENSION ResourceDimension;
    D3DX11_IMAGE_FILE_FORMAT ImageFileFormat;
} D3DX11_IMAGE_INFO;
typedef D3DX11_IMAGE_INFO D3DX10_IMAGE_INFO;

typedef struct D3DX11_IMAGE_LOAD_INFO
{
    UINT Width;
    UINT Height;
    UINT Depth;
    UINT FirstMipLevel;
    UINT MipLevels;
    D3D11_USAGE Usage;
    UINT BindFlags;
    UINT CpuAccessFlags;
    UINT MiscFlags;
    DXGI_FORMAT Format;
    UINT Filter;
    UINT MipFilter;
    D3DX11_IMAGE_INFO* pSrcInfo;

    D3DX11_IMAGE_LOAD_INFO()
    {
        Width = D3DX11_DEFAULT;
        Height = D3DX11_DEFAULT;
        Depth = D3DX11_DEFAULT;
        FirstMipLevel = D3DX11_DEFAULT;
        MipLevels = D3DX11_DEFAULT;
        Usage = (D3D11_USAGE)D3DX11_DEFAULT;
        BindFlags = D3DX11_DEFAULT;
        CpuAccessFlags = D3DX11_DEFAULT;
        MiscFlags = D3DX11_DEFAULT;
        Format = DXGI_FORMAT_FROM_FILE;
        Filter = D3DX11_DEFAULT;
        MipFilter = D3DX11_DEFAULT;
        pSrcInfo = NULL;
    }
} D3DX11_IMAGE_LOAD_INFO;
typedef D3DX11_IMAGE_LOAD_INFO D3DX10_IMAGE_LOAD_INFO;

typedef struct _D3DX11_TEXTURE_LOAD_INFO
{
    D3D11_BOX* pSrcBox;
    D3D11_BOX* pDstBox;
    UINT SrcFirstMip;
    UINT DstFirstMip;
    UINT NumMips;
    UINT SrcFirstElement;
    UINT DstFirstElement;
    UINT NumElements;
    UINT Filter;
    UINT MipFilter;

    _D3DX11_TEXTURE_LOAD_INFO()
    {
        pSrcBox = NULL;
        pDstBox = NULL;
        SrcFirstMip = 0;
        DstFirstMip = 0;
        NumMips = D3DX11_DEFAULT;
        SrcFirstElement = 0;
        DstFirstElement = 0;
        NumElements = D3DX11_DEFAULT;
        Filter = D3DX11_DEFAULT;
        MipFilter = D3DX11_DEFAULT;
    }
} D3DX11_TEXTURE_LOAD_INFO;
typedef D3DX11_TEXTURE_LOAD_INFO D3DX10_TEXTURE_LOAD_INFO;

extern "C"
{
    HRESULT WINAPI D3DX11GetImageInfoFromMemory(LPCVOID pSrcData, SIZE_T SrcDataSize,
                                                ID3DX11ThreadPump* pPump, D3DX11_IMAGE_INFO* pSrcInfo, HRESULT* pHResult);
    HRESULT WINAPI D3DX10GetImageInfoFromMemory(LPCVOID pSrcData, SIZE_T SrcDataSize,
                                                ID3DX10ThreadPump* pPump, D3DX10_IMAGE_INFO* pSrcInfo, HRESULT* pHResult);
    HRESULT WINAPI D3DX11CreateTextureFromMemory(ID3D11Device* pDevice, LPCVOID pSrcData,
                                                 SIZE_T SrcDataSize, D3DX11_IMAGE_LOAD_INFO* pLoadInfo, ID3DX11ThreadPump* pPump,
                                                 ID3D11Resource** ppTexture, HRESULT* pHResult);
    HRESULT WINAPI D3DX10CreateTextureFromMemory(ID3D11Device* pDevice, LPCVOID pSrcData,
                                                 SIZE_T SrcDataSize, D3DX10_IMAGE_LOAD_INFO* pLoadInfo, ID3DX10ThreadPump* pPump,
                                                 ID3D11Resource** ppTexture, HRESULT* pHResult);
    HRESULT WINAPI D3DX11FilterTexture(ID3D11DeviceContext* pContext, ID3D11Resource* pTexture,
                                       UINT SrcLevel, UINT MipFilter);
    HRESULT WINAPI D3DX10FilterTexture(ID3D11DeviceContext* pContext, ID3D11Resource* pTexture,
                                       UINT SrcLevel, UINT MipFilter);
    HRESULT WINAPI D3DX11SaveTextureToFileA(ID3D11DeviceContext* pContext, ID3D11Resource* pSrcTexture,
                                            D3DX11_IMAGE_FILE_FORMAT DestFormat, LPCSTR pDestFile);
    HRESULT WINAPI D3DX11SaveTextureToFileW(ID3D11DeviceContext* pContext, ID3D11Resource* pSrcTexture,
                                            D3DX11_IMAGE_FILE_FORMAT DestFormat, LPCWSTR pDestFile);
    HRESULT WINAPI D3DX10SaveTextureToFile(ID3D11Resource* pSrcTexture,
                                           D3DX10_IMAGE_FILE_FORMAT DestFormat, LPCSTR pDestFile);
    HRESULT WINAPI D3DX11SaveTextureToMemory(ID3D11DeviceContext* pContext, ID3D11Resource* pSrcTexture,
                                             D3DX11_IMAGE_FILE_FORMAT DestFormat, ID3DBlob** ppDestBlob, UINT Flags);
    HRESULT WINAPI D3DX10SaveTextureToMemory(ID3D11Resource* pSrcTexture,
                                             D3DX10_IMAGE_FILE_FORMAT DestFormat, ID3DBlob** ppDestBlob, UINT Flags);
    HRESULT WINAPI D3DX11LoadTextureFromTexture(ID3D11DeviceContext* pContext, ID3D11Resource* pSrcTexture,
                                                D3DX11_TEXTURE_LOAD_INFO* pLoadInfo, ID3D11Resource* pDstTexture);
    HRESULT WINAPI D3DX10LoadTextureFromTexture(ID3D11Resource* pSrcTexture,
                                                D3DX10_TEXTURE_LOAD_INFO* pLoadInfo, ID3D11Resource* pDstTexture);
    HRESULT WINAPI D3DX11CreateShaderResourceViewFromMemory(ID3D11Device* pDevice, LPCVOID pSrcData,
                                                            SIZE_T SrcDataSize, D3DX11_IMAGE_LOAD_INFO* pLoadInfo, ID3DX11ThreadPump* pPump,
                                                            ID3D11ShaderResourceView** ppSRV, HRESULT* pHResult);
}

#ifndef UNICODE
#define D3DX11SaveTextureToFile D3DX11SaveTextureToFileA
#define D3DX10SaveTextureToFile D3DX10SaveTextureToFile
#endif

#endif
