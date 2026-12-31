#include "stdafx.h"

#include "../Include/xrRender/DrawUtils.h"
#include "Render.h"
#include "IGame_Persistent.h"
#include "XR_IOConsole.h"
#include "MonitorList.h"
#ifndef _WIN32
#include "xr_sdl_window.h"
#endif

#if defined(STATIC_RENDERER_R4)
#include "../Layers/xrRenderPC_R4/NGXWrapper.h"
#ifdef _WIN32
#include "../Layers/xrRenderPC_R4/FSR3Wrapper.h"
#endif
#endif

void CRenderDevice::_Destroy(BOOL bKeepTextures)
{
    DU->OnDeviceDestroy();

    // before destroy
    b_is_Ready = FALSE;
    Statistic->OnDeviceDestroy();
    m_imgui.OnDeviceDestroy();
    ::Render->destroy();
    m_pRender->OnDeviceDestroy(bKeepTextures);
    //Resources->OnDeviceDestroy (bKeepTextures);
    //RCache.OnDeviceDestroy ();

    Memory.mem_compact();
}

void CRenderDevice::Destroy(void)
{
    if (!b_is_Ready)
        return;

#if defined(STATIC_RENDERER_R4)
    g_SLWrapper.SL_Shutdown();
    PCL_currentFrame = nullptr;
    slDoPCL = false;
#endif

    Log("Destroying Direct3D...");

    ShowCursor(TRUE);
    ClipCursor(NULL);
    m_pRender->ValidateHW();

    _Destroy(FALSE);

    // real destroy
    m_pRender->DestroyHW();

    //xr_delete (Resources);
    //HW.DestroyDevice ();

    seqRender.R.clear();
    seqAppActivate.R.clear();
    seqAppDeactivate.R.clear();
    seqAppStart.R.clear();
    seqAppEnd.R.clear();
    seqFrame.R.clear();
    seqFrameMT.R.clear();
    seqDeviceReset.R.clear();
    seqParallel.clear();
    seqParallelRender.clear();

    RenderFactory->DestroyRenderDeviceRender(m_pRender);
    m_pRender = 0;
    xr_delete(Statistic);
}

#include "IGame_Level.h"
#include "CustomHUD.h"
extern bool use_reshade;
extern bool init_reshade();
extern void unregister_reshade();
extern u32 g_screenmode;
extern void GetMonitorResolution(u32& horizontal, u32& vertical);
extern void GetMonitorPosition(int& x, int& y);
extern ENGINE_API u32 psCurrentVidMode[];

void CRenderDevice::Reset(bool precache)
{
    PROF_EVENT("CRenderDevice::Reset", PROF_CAT(Rendering));

    // The main thread may be rendering, so it runs the reset at the start of its next frame
    if (!IsMainThread())
    {
        Engine.Event.Defer("KERNEL:console", size_t(xr_strdup("vid_restart")));
        return;
    }

#ifdef _WIN32
    if (use_reshade)
        unregister_reshade();
#endif
    use_reshade = false;

    m_imgui.OnDeviceResetBegin();

    u32 dwWidth_before = dwWidth;
    u32 dwHeight_before = dwHeight;

    ShowCursor(TRUE);
    u32 tm_start = TimerAsync();

#ifndef _WIN32
    {
        u32 w, h;
        GetMonitorResolution(w, h);
        const u32 monitorW = w;
        const u32 monitorH = h;
        int monX, monY;
        GetMonitorPosition(monX, monY);
        bool fullscreen = (g_screenmode != 0);
        bool borderless = (g_screenmode == 2);
        int winX = monX;
        int winY = monY;
        if (!fullscreen)
        {
            w = psCurrentVidMode[0] ? psCurrentVidMode[0] : w;
            h = psCurrentVidMode[1] ? psCurrentVidMode[1] : h;
            winX = monX + ((int)monitorW - (int)w) / 2;
            winY = monY + ((int)monitorH - (int)h) / 2;
        }
        else
        {
            w = dwWidth ? dwWidth : w;
            h = dwHeight ? dwHeight : h;
        }
        xr::sdl::SetWindowGeometry((SDL_Window*)m_hWnd, winX, winY, (int)w, (int)h, fullscreen, borderless);
    }
#endif

    m_pRender->Reset(m_hWnd, dwWidth, dwHeight, fWidth_2, fHeight_2);

    if (g_pGamePersistent)
        g_pGamePersistent->Environment().bNeed_re_create_env = TRUE;

    _SetupStates();
    if (precache)
        PreCache(20, true, false);
    u32 tm_end = TimerAsync();
    Msg("*** RESET [%d ms]", tm_end - tm_start);

    // TODO: Remove this! It may hide crash
    Memory.mem_compact();

    seqDeviceReset.Process(rp_DeviceReset);

    if (dwWidth_before != dwWidth || dwHeight_before != dwHeight)
    {
        seqResolutionChanged.Process(rp_ScreenResolutionChanged);
    }

#ifdef _WIN32
    if (g_screenmode == 1)
    {
        u32 w, h;
        int monX, monY;
        GetMonitorResolution(w, h);
        GetMonitorPosition(monX, monY);
        SetWindowLongPtr(Device.m_hWnd, GWL_STYLE, WS_VISIBLE | WS_POPUP);
        SetWindowPos(Device.m_hWnd, HWND_TOP, monX, monY, w, h, SWP_FRAMECHANGED);
    }
#endif

#ifndef DEDICATED_SERVER
    ShowCursor(FALSE);
#ifdef _WIN32
    RECT winRect;
    GetClientRect(m_hWnd, &winRect);
    clientWidth = winRect.right;
    clientHeight = winRect.bottom;
    MapWindowPoints(m_hWnd, nullptr, reinterpret_cast<LPPOINT>(&winRect), 2);
    ClipCursor(&winRect);
#else
    {
        int cw = 0, ch = 0;
        xr::sdl::GetClientSize((SDL_Window*)m_hWnd, &cw, &ch);
        clientWidth = (u32)cw;
        clientHeight = (u32)ch;
    }
#endif
#endif

    m_imgui.OnDeviceResetEnd();
#ifdef _WIN32
    use_reshade = init_reshade();
#else
    use_reshade = false;
#endif

#if defined(STATIC_RENDERER_R4)
    g_SLWrapper.Update_DLSSOptions();
#ifdef _WIN32
    g_FSR3Wrapper.InitFSR3();
#endif
#endif
}

bool CRenderDevice::ChangeOutputMonitor(HMONITOR hTargetMon)
{
    static bool s_swap_in_progress = false;
    if (!b_is_Ready)
        return false;
    if (s_swap_in_progress)
        return false;
    if (IsIconic(m_hWnd))
    {
        Msg("* vid_monitor: window is minimised, deferring monitor switch to restart");
        return false;
    }

    if (hTargetMon == GetStartupMonitor())
    {
        Msg("* vid_monitor: already on target monitor, no-op");
        return true;
    }

    struct SwapGuard
    {
        bool& flag;
        SwapGuard(bool& f) : flag(f)
        {
            flag = true;
        }
        ~SwapGuard()
        {
            flag = false;
        }
    } guard(s_swap_in_progress);

#ifdef _WIN32
    if (use_reshade)
        unregister_reshade();
#endif
    use_reshade = false;

    m_imgui.OnDeviceResetBegin();
    ShowCursor(TRUE);

    u32 dwWidth_before = dwWidth;
    u32 dwHeight_before = dwHeight;

    bool switched = m_pRender->SwitchOutputMonitor(hTargetMon, m_hWnd,
                                                   g_screenmode,
                                                   psCurrentVidMode[0], psCurrentVidMode[1]);

    if (!switched)
    {
        m_imgui.OnDeviceResetEnd();
        ShowCursor(FALSE);
#ifdef _WIN32
        use_reshade = init_reshade();
#else
        use_reshade = false;
#endif
        return false;
    }

    m_pRender->Reset(m_hWnd, dwWidth, dwHeight, fWidth_2, fHeight_2);

    if (g_pGamePersistent)
        g_pGamePersistent->Environment().bNeed_re_create_env = TRUE;

    _SetupStates();
    PreCache(20, true, false);

    seqDeviceReset.Process(rp_DeviceReset);

    if (dwWidth_before != dwWidth || dwHeight_before != dwHeight)
        seqResolutionChanged.Process(rp_ScreenResolutionChanged);

#ifndef DEDICATED_SERVER
    ShowCursor(FALSE);
#ifdef _WIN32
    RECT winRect;
    GetClientRect(m_hWnd, &winRect);
    clientWidth = winRect.right;
    clientHeight = winRect.bottom;
    MapWindowPoints(m_hWnd, nullptr, reinterpret_cast<LPPOINT>(&winRect), 2);
    ClipCursor(&winRect);
#else
    {
        int cw = 0, ch = 0;
        xr::sdl::GetClientSize((SDL_Window*)m_hWnd, &cw, &ch);
        clientWidth = (u32)cw;
        clientHeight = (u32)ch;
    }
#endif
#endif

    m_imgui.OnDeviceResetEnd();
#ifdef _WIN32
    use_reshade = init_reshade();
#else
    use_reshade = false;
#endif

    Msg("* vid_monitor: live switch succeeded");
    return true;
}
