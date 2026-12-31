// Additional small stubs/globals required when the original R4 DX11 renderer is
// built into the Linux xray_monolith_dxvk target.
#include "../../xrEngine/stdafx.h"
#include <d3dx9.h>
#include "compat_include/d3dx_compat.h"
#include "../../Include/xrAPI/xrAPI.h"
#include "../../xrEngine/tntQAVI.h"
#include "dxvk_upscaler_stubs.h"

ID3D11DeviceContext* g_dxvk_immediate_context = nullptr;

IRender_interface* Render = nullptr;
dxRenderFactory* RenderFactory = nullptr;
CDUInterface* DU = nullptr;
xr_token* vid_mode_token = nullptr;
IUIRender* UIRender = nullptr;
CGameMtlLibrary* PGMLib = nullptr;
IDebugRender* DRender = nullptr;

void SLWrapper::SL_Shutdown()
{
}
void SLWrapper::Update_DLSSOptions()
{
}

bool init_reshade()
{
    return false;
}
void unregister_reshade()
{
}
void render_reshade_effects()
{
}

CAviPlayerCustom::CAviPlayerCustom()
{
    alpha = nullptr;
    m_pMovieIndex = nullptr;
    m_pMovieData = nullptr;
    m_aviIC = nullptr;
    m_pDecompressedBuf = nullptr;
    memset(&m_biOutFormat, 0, sizeof(m_biOutFormat));
    memset(&m_biInFormat, 0, sizeof(m_biInFormat));
    m_fRate = 0.f;
    m_fCurrentRate = 0.f;
    m_dwFrameTotal = 0;
    m_dwFrameCurrent = 0;
    m_dwFirstFrameOffset = 0;
    m_dwWidth = 0;
    m_dwHeight = 0;
}

CAviPlayerCustom::~CAviPlayerCustom()
{
    if (alpha)
        xr_delete(alpha);
    if (m_pMovieIndex)
        xr_free(m_pMovieIndex);
    if (m_pMovieData)
        xr_free(m_pMovieData);
    if (m_pDecompressedBuf)
        xr_free(m_pDecompressedBuf);
}

BOOL CAviPlayerCustom::Load(char*)
{
    return FALSE;
}
BOOL CAviPlayerCustom::GetFrame(BYTE** pDest)
{
    if (pDest)
        *pDest = nullptr;
    return FALSE;
}
VOID CAviPlayerCustom::GetSize(DWORD* dwWidth, DWORD* dwHeight)
{
    if (dwWidth)
        *dwWidth = m_dwWidth;
    if (dwHeight)
        *dwHeight = m_dwHeight;
}
DWORD CAviPlayerCustom::CalcFrame()
{
    return m_dwFrameCurrent;
}
VOID CAviPlayerCustom::PreRoll(DWORD)
{
}
BOOL CAviPlayerCustom::DecompressFrame(DWORD)
{
    return FALSE;
}
INT CAviPlayerCustom::SetSpeed(INT)
{
    return 0;
}
