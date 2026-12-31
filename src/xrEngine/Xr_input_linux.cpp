// SDL2-based replacement for Xr_input.cpp (DirectInput) on Linux.
// Maintains the same CInput interface and DIK scan-code space as the Windows
// engine so game code using DIK_* constants works unchanged.
#ifndef _WIN32

#include "stdafx.h"
#pragma hdrstop

#include "xr_input.h"
#include "IInputReceiver.h"

#include <SDL.h>
#include <cstring>

CInput* pInput = NULL;
IInputReceiver dummyController;

ENGINE_API float psMouseSens = 1.f;
ENGINE_API float psMouseSensScale = 1.f;
ENGINE_API float psMouseSensVerticalK = 1.f;
ENGINE_API Flags32 psMouseInvert = {FALSE};

float stop_vibration_time = flt_max;
int MOUSEBUFFERSIZE = 1024;
int KEYBOARDBUFFERSIZE = 128;

static bool g_exclusive = false;
static bool g_mouse_acquired = true;
static bool g_kbd_acquired = true;
static bool g_mouse_inited = false;
static int g_last_mx = 0, g_last_my = 0;

static SDL_Scancode dik_to_scancode(int dik)
{
    switch (dik)
    {
    case DIK_ESCAPE:
        return SDL_SCANCODE_ESCAPE;
    case DIK_1:
        return SDL_SCANCODE_1;
    case DIK_2:
        return SDL_SCANCODE_2;
    case DIK_3:
        return SDL_SCANCODE_3;
    case DIK_4:
        return SDL_SCANCODE_4;
    case DIK_5:
        return SDL_SCANCODE_5;
    case DIK_6:
        return SDL_SCANCODE_6;
    case DIK_7:
        return SDL_SCANCODE_7;
    case DIK_8:
        return SDL_SCANCODE_8;
    case DIK_9:
        return SDL_SCANCODE_9;
    case DIK_0:
        return SDL_SCANCODE_0;
    case DIK_MINUS:
        return SDL_SCANCODE_MINUS;
    case DIK_EQUALS:
        return SDL_SCANCODE_EQUALS;
    case DIK_BACK:
        return SDL_SCANCODE_BACKSPACE;
    case DIK_TAB:
        return SDL_SCANCODE_TAB;
    case DIK_Q:
        return SDL_SCANCODE_Q;
    case DIK_W:
        return SDL_SCANCODE_W;
    case DIK_E:
        return SDL_SCANCODE_E;
    case DIK_R:
        return SDL_SCANCODE_R;
    case DIK_T:
        return SDL_SCANCODE_T;
    case DIK_Y:
        return SDL_SCANCODE_Y;
    case DIK_U:
        return SDL_SCANCODE_U;
    case DIK_I:
        return SDL_SCANCODE_I;
    case DIK_O:
        return SDL_SCANCODE_O;
    case DIK_P:
        return SDL_SCANCODE_P;
    case DIK_LBRACKET:
        return SDL_SCANCODE_LEFTBRACKET;
    case DIK_RBRACKET:
        return SDL_SCANCODE_RIGHTBRACKET;
    case DIK_RETURN:
        return SDL_SCANCODE_RETURN;
    case DIK_LCONTROL:
        return SDL_SCANCODE_LCTRL;
    case DIK_A:
        return SDL_SCANCODE_A;
    case DIK_S:
        return SDL_SCANCODE_S;
    case DIK_D:
        return SDL_SCANCODE_D;
    case DIK_F:
        return SDL_SCANCODE_F;
    case DIK_G:
        return SDL_SCANCODE_G;
    case DIK_H:
        return SDL_SCANCODE_H;
    case DIK_J:
        return SDL_SCANCODE_J;
    case DIK_K:
        return SDL_SCANCODE_K;
    case DIK_L:
        return SDL_SCANCODE_L;
    case DIK_SEMICOLON:
        return SDL_SCANCODE_SEMICOLON;
    case DIK_APOSTROPHE:
        return SDL_SCANCODE_APOSTROPHE;
    case DIK_GRAVE:
        return SDL_SCANCODE_GRAVE;
    case DIK_LSHIFT:
        return SDL_SCANCODE_LSHIFT;
    case DIK_BACKSLASH:
        return SDL_SCANCODE_BACKSLASH;
    case DIK_Z:
        return SDL_SCANCODE_Z;
    case DIK_X:
        return SDL_SCANCODE_X;
    case DIK_C:
        return SDL_SCANCODE_C;
    case DIK_V:
        return SDL_SCANCODE_V;
    case DIK_B:
        return SDL_SCANCODE_B;
    case DIK_N:
        return SDL_SCANCODE_N;
    case DIK_M:
        return SDL_SCANCODE_M;
    case DIK_COMMA:
        return SDL_SCANCODE_COMMA;
    case DIK_PERIOD:
        return SDL_SCANCODE_PERIOD;
    case DIK_SLASH:
        return SDL_SCANCODE_SLASH;
    case DIK_RSHIFT:
        return SDL_SCANCODE_RSHIFT;
    case DIK_MULTIPLY:
        return SDL_SCANCODE_KP_MULTIPLY;
    case DIK_LMENU:
        return SDL_SCANCODE_LALT;
    case DIK_SPACE:
        return SDL_SCANCODE_SPACE;
    case DIK_CAPITAL:
        return SDL_SCANCODE_CAPSLOCK;
    case DIK_F1:
        return SDL_SCANCODE_F1;
    case DIK_F2:
        return SDL_SCANCODE_F2;
    case DIK_F3:
        return SDL_SCANCODE_F3;
    case DIK_F4:
        return SDL_SCANCODE_F4;
    case DIK_F5:
        return SDL_SCANCODE_F5;
    case DIK_F6:
        return SDL_SCANCODE_F6;
    case DIK_F7:
        return SDL_SCANCODE_F7;
    case DIK_F8:
        return SDL_SCANCODE_F8;
    case DIK_F9:
        return SDL_SCANCODE_F9;
    case DIK_F10:
        return SDL_SCANCODE_F10;
    case DIK_F11:
        return SDL_SCANCODE_F11;
    case DIK_F12:
        return SDL_SCANCODE_F12;
    case DIK_NUMLOCK:
        return SDL_SCANCODE_NUMLOCKCLEAR;
    case DIK_SCROLL:
        return SDL_SCANCODE_SCROLLLOCK;
    case DIK_NUMPAD7:
        return SDL_SCANCODE_KP_7;
    case DIK_NUMPAD8:
        return SDL_SCANCODE_KP_8;
    case DIK_NUMPAD9:
        return SDL_SCANCODE_KP_9;
    case DIK_SUBTRACT:
        return SDL_SCANCODE_KP_MINUS;
    case DIK_NUMPAD4:
        return SDL_SCANCODE_KP_4;
    case DIK_NUMPAD5:
        return SDL_SCANCODE_KP_5;
    case DIK_NUMPAD6:
        return SDL_SCANCODE_KP_6;
    case DIK_ADD:
        return SDL_SCANCODE_KP_PLUS;
    case DIK_NUMPAD1:
        return SDL_SCANCODE_KP_1;
    case DIK_NUMPAD2:
        return SDL_SCANCODE_KP_2;
    case DIK_NUMPAD3:
        return SDL_SCANCODE_KP_3;
    case DIK_NUMPAD0:
        return SDL_SCANCODE_KP_0;
    case DIK_DECIMAL:
        return SDL_SCANCODE_KP_PERIOD;
    case DIK_OEM_102:
        return SDL_SCANCODE_NONUSBACKSLASH;
    case DIK_KANA:
        return SDL_SCANCODE_LANG1;
    case DIK_CONVERT:
        return SDL_SCANCODE_INTERNATIONAL2;
    case DIK_NOCONVERT:
        return SDL_SCANCODE_INTERNATIONAL5;
    case DIK_YEN:
        return SDL_SCANCODE_INTERNATIONAL1;
    case DIK_NUMPADENTER:
        return SDL_SCANCODE_KP_ENTER;
    case DIK_RCONTROL:
        return SDL_SCANCODE_RCTRL;
    case DIK_DIVIDE:
        return SDL_SCANCODE_KP_DIVIDE;
    case DIK_SYSRQ:
        return SDL_SCANCODE_PRINTSCREEN;
    case DIK_RMENU:
        return SDL_SCANCODE_RALT;
    case DIK_PAUSE:
        return SDL_SCANCODE_PAUSE;
    case DIK_HOME:
        return SDL_SCANCODE_HOME;
    case DIK_UP:
        return SDL_SCANCODE_UP;
    case DIK_PRIOR:
        return SDL_SCANCODE_PAGEUP;
    case DIK_LEFT:
        return SDL_SCANCODE_LEFT;
    case DIK_RIGHT:
        return SDL_SCANCODE_RIGHT;
    case DIK_END:
        return SDL_SCANCODE_END;
    case DIK_DOWN:
        return SDL_SCANCODE_DOWN;
    case DIK_NEXT:
        return SDL_SCANCODE_PAGEDOWN;
    case DIK_INSERT:
        return SDL_SCANCODE_INSERT;
    case DIK_DELETE:
        return SDL_SCANCODE_DELETE;
    case DIK_LWIN:
        return SDL_SCANCODE_LGUI;
    case DIK_RWIN:
        return SDL_SCANCODE_RGUI;
    case DIK_APPS:
        return SDL_SCANCODE_APPLICATION;
    default:
        return SDL_SCANCODE_UNKNOWN;
    }
}

CInput::CInput(BOOL bExclusive, int deviceForInit)
{
    (void)deviceForInit;
    g_exclusive = !!bExclusive;
    pDI = nullptr;
    pMouse = nullptr;
    pKeyboard = nullptr;
    mouse_property.mouse_dt = 25;

    ZeroMemory(mouseState, sizeof(mouseState));
    ZeroMemory(KBState, sizeof(KBState));
    ZeroMemory(timeStamp, sizeof(timeStamp));
    ZeroMemory(timeSave, sizeof(timeSave));
    ZeroMemory(offs, sizeof(offs));
    dwCurTime = 0;
    g_mouse_acquired = true;
    g_kbd_acquired = true;
    g_mouse_inited = false;

    iCapture(&dummyController);

#ifdef ENGINE_BUILD
    Device.seqAppActivate.Add(this);
    Device.seqAppDeactivate.Add(this, REG_PRIORITY_HIGH);
    Device.seqFrame.Add(this, REG_PRIORITY_HIGH);
#endif
    Msg("* [INPUT] SDL2 input initialized");
}

CInput::~CInput()
{
#ifdef ENGINE_BUILD
    Device.seqFrame.Remove(this);
    Device.seqAppDeactivate.Remove(this);
    Device.seqAppActivate.Remove(this);
#endif
    if (!cbStack.empty() && cbStack.back() == &dummyController)
        cbStack.pop_back();
}

HRESULT CInput::CreateInputDevice(LPDIRECTINPUTDEVICE8* device, GUID, const DIDATAFORMAT*, u32, u32)
{
    if (device)
        *device = nullptr;
    return E_NOTIMPL;
}

void CInput::SetAllAcquire(BOOL bAcquire)
{
    SetMouseAcquire(bAcquire);
    SetKBDAcquire(bAcquire);
}

void CInput::SetMouseAcquire(BOOL bAcquire)
{
    g_mouse_acquired = !!bAcquire;
}
void CInput::SetKBDAcquire(BOOL bAcquire)
{
    g_kbd_acquired = !!bAcquire;
}

void CInput::resetMouseState()
{
    ZeroMemory(mouseState, sizeof(mouseState));
    ZeroMemory(offs, sizeof(offs));
    ZeroMemory(timeStamp, sizeof(timeStamp));
    ZeroMemory(timeSave, sizeof(timeSave));
    g_mouse_inited = false;
}

void CInput::KeyUpdate()
{
    if (cbStack.empty())
        return;

    SDL_PumpEvents();
    const Uint8* state = SDL_GetKeyboardState(NULL);
    if (!state)
        return;

    static BOOL prev[COUNT_KB_BUTTONS] = {};
    for (int dik = 1; dik < COUNT_KB_BUTTONS; ++dik)
    {
        SDL_Scancode sc = dik_to_scancode(dik);
        BOOL now = (sc != SDL_SCANCODE_UNKNOWN && state[sc]) ? TRUE : FALSE;
        if (g_kbd_acquired)
        {
            if (now && !prev[dik])
                cbStack.back()->IR_OnKeyboardPress(dik);
            else if (!now && prev[dik])
                cbStack.back()->IR_OnKeyboardRelease(dik);
            if (now)
                cbStack.back()->IR_OnKeyboardHold(dik);
        }
        prev[dik] = now;
        KBState[dik] = now;
    }
}

void CInput::MouseUpdate()
{
    if (cbStack.empty() || !g_mouse_acquired)
        return;

    SDL_PumpEvents();
    int mx = 0, my = 0;
    Uint32 buttons = SDL_GetMouseState(&mx, &my);
    int rdx = 0, rdy = 0;
    SDL_GetRelativeMouseState(&rdx, &rdy);

    if (!g_mouse_inited)
    {
        g_mouse_inited = true;
        g_last_mx = mx;
        g_last_my = my;
        rdx = rdy = 0;
    }
    g_last_mx = mx;
    g_last_my = my;

    // Keep the same contract as the DirectInput path: pass raw device
    // deltas here. Player sensitivity, vertical scale and inversion are
    // applied by the receiver (CActor/UI/vehicles), not by CInput.
    offs[0] = rdx;
    offs[1] = rdy;

    if (rdx || rdy)
        cbStack.back()->IR_OnMouseMove(rdx, rdy);

    for (int b = 0; b < COUNT_MOUSE_BUTTONS; ++b)
    {
        // DirectInput button order is left, right, middle, X1, X2; SDL's
        // button constants are left, middle, right, X1, X2.
        Uint8 sdl_button = 0;
        switch (b)
        {
        case 0:
            sdl_button = SDL_BUTTON_LEFT;
            break;
        case 1:
            sdl_button = SDL_BUTTON_RIGHT;
            break;
        case 2:
            sdl_button = SDL_BUTTON_MIDDLE;
            break;
        case 3:
            sdl_button = SDL_BUTTON_X1;
            break;
        case 4:
            sdl_button = SDL_BUTTON_X2;
            break;
        default:
            break;
        }
        BOOL now = (sdl_button && (buttons & SDL_BUTTON(sdl_button))) ? TRUE : FALSE;
        if (now && !mouseState[b])
            cbStack.back()->IR_OnMousePress(b);
        else if (!now && mouseState[b])
            cbStack.back()->IR_OnMouseRelease(b);
        if (now)
            cbStack.back()->IR_OnMouseHold(b);
        mouseState[b] = now;
    }
}

void CInput::iCapture(IInputReceiver* p)
{
    VERIFY(p);
    if (!cbStack.empty() && cbStack.back() == p)
        return;
    if (!cbStack.empty())
        cbStack.back()->IR_OnDeactivate();
    cbStack.push_back(p);
    cbStack.back()->IR_OnActivate();
    ZeroMemory(timeStamp, sizeof(timeStamp));
    ZeroMemory(timeSave, sizeof(timeSave));
    ZeroMemory(offs, sizeof(offs));
}

void CInput::iRelease(IInputReceiver* p)
{
    if (cbStack.empty())
        return;
    if (p == cbStack.back())
    {
        cbStack.back()->IR_OnDeactivate();
        cbStack.pop_back();
        if (!cbStack.empty())
            cbStack.back()->IR_OnActivate();
    }
    else
    {
        u32 cnt = cbStack.size();
        for (; cnt > 0; --cnt)
            if (cbStack[cnt - 1] == p)
            {
                auto it = cbStack.begin();
                std::advance(it, cnt - 1);
                cbStack.erase(it);
                cbStack[cnt - 1]->IR_OnReleasedBelow(p);
                break;
            }
    }
}

BOOL CInput::iGetAsyncKeyState(int dik)
{
    if (dik < COUNT_KB_BUTTONS)
        return !!KBState[dik];
#define MOUSE_1 (0xED + 100)
#define MOUSE_8 (0xED + 107)
    if (dik >= MOUSE_1 && dik <= MOUSE_8)
        return iGetAsyncBtnState(dik - MOUSE_1);
    return FALSE;
}

BOOL CInput::iGetAsyncBtnState(int btn)
{
    if (btn < 0 || btn >= COUNT_MOUSE_BUTTONS)
        return FALSE;
    return !!mouseState[btn];
}

void CInput::OnAppActivate(void)
{
    if (CurrentIR())
        CurrentIR()->IR_OnActivate();
    SetAllAcquire(true);
    ZeroMemory(mouseState, sizeof(mouseState));
    ZeroMemory(KBState, sizeof(KBState));
    ZeroMemory(timeStamp, sizeof(timeStamp));
    ZeroMemory(timeSave, sizeof(timeSave));
    ZeroMemory(offs, sizeof(offs));
    g_mouse_inited = false;
}

void CInput::OnAppDeactivate(void)
{
    if (CurrentIR())
        CurrentIR()->IR_OnDeactivate();
    SetAllAcquire(false);
    ZeroMemory(mouseState, sizeof(mouseState));
    ZeroMemory(KBState, sizeof(KBState));
    ZeroMemory(timeStamp, sizeof(timeStamp));
    ZeroMemory(timeSave, sizeof(timeSave));
    ZeroMemory(offs, sizeof(offs));
}

void CInput::DeactivateSoft()
{
    if (CurrentIR())
        CurrentIR()->IR_OnDeactivate();
    ZeroMemory(mouseState, sizeof(mouseState));
    ZeroMemory(KBState, sizeof(KBState));
    ZeroMemory(timeStamp, sizeof(timeStamp));
    ZeroMemory(timeSave, sizeof(timeSave));
    ZeroMemory(offs, sizeof(offs));
    g_mouse_inited = false;
}

void CInput::OnFrame(void)
{
    PROF_EVENT("CInput::OnFrame", PROF_CAT(Input));
    if (RDEVICE.Statistic)
        RDEVICE.Statistic->Input.Begin();
    dwCurTime = RDEVICE.TimerAsync_MMT();
    KeyUpdate();
    MouseUpdate();
    if (RDEVICE.Statistic)
        RDEVICE.Statistic->Input.End();
}

IInputReceiver* CInput::CurrentIR()
{
    return cbStack.empty() ? nullptr : cbStack.back();
}

IInputReceiver* CInput::ReceiverBelow(IInputReceiver* p)
{
    for (u32 i = cbStack.size(); i > 1; --i)
        if (cbStack[i - 1] == p)
            return cbStack[i - 2];
    return nullptr;
}

void CInput::unacquire()
{
    SetAllAcquire(false);
}

void CInput::acquire(const bool& exclusive)
{
    g_exclusive = exclusive;
    SetAllAcquire(true);
}

void CInput::exclusive_mode(const bool& exclusive)
{
    g_exclusive = exclusive;
    unacquire();
    acquire(exclusive);
}

bool CInput::get_exclusive_mode()
{
    return g_exclusive;
}

void CInput::feedback(u16, u16, float time)
{
    stop_vibration_time = RDEVICE.fTimeGlobal + time;
}

bool CInput::get_dik_name(int dik, LPSTR dest_str, int dest_sz)
{
    if (!dest_str || dest_sz <= 0)
        return false;
    SDL_Scancode sc = dik_to_scancode(dik);
    const char* name = sc != SDL_SCANCODE_UNKNOWN ? SDL_GetScancodeName(sc) : nullptr;
    if (!name || !*name)
        return false;
    xr_strcpy(dest_str, (size_t)dest_sz, name);
    return true;
}

bool CInput::dik_to_text(int dik, bool shift, bool caps, bool ctrl, bool alt, bool, LPSTR dest, int dest_sz)
{
    if (!dest || dest_sz <= 1)
        return false;
    dest[0] = 0;
    if (ctrl || alt)
        return false;

    SDL_Scancode sc = dik_to_scancode(dik);
    if (sc == SDL_SCANCODE_UNKNOWN)
        return false;
    SDL_Keycode key = SDL_GetKeyFromScancode(sc);
    char out = 0;

    if (key >= SDLK_a && key <= SDLK_z)
    {
        out = (char)('a' + (key - SDLK_a));
        bool upper = shift ^ caps;
        if (upper)
            out = (char)(out - 'a' + 'A');
    }
    else if (key >= SDLK_0 && key <= SDLK_9)
    {
        static const char shifted_digits[] = ")!@#$%^&*(";
        int idx = key - SDLK_0;
        out = shift ? shifted_digits[idx] : (char)('0' + idx);
    }
    else if (key == SDLK_SPACE)
        out = ' ';
    else if (key == SDLK_MINUS)
        out = shift ? '_' : '-';
    else if (key == SDLK_EQUALS)
        out = shift ? '+' : '=';
    else if (key == SDLK_LEFTBRACKET)
        out = shift ? '{' : '[';
    else if (key == SDLK_RIGHTBRACKET)
        out = shift ? '}' : ']';
    else if (key == SDLK_BACKSLASH)
        out = shift ? '|' : '\\';
    else if (key == SDLK_SEMICOLON)
        out = shift ? ':' : ';';
    else if (key == SDLK_QUOTE)
        out = shift ? '"' : '\'';
    else if (key == SDLK_BACKQUOTE)
        out = shift ? '~' : '`';
    else if (key == SDLK_COMMA)
        out = shift ? '<' : ',';
    else if (key == SDLK_PERIOD)
        out = shift ? '>' : '.';
    else if (key == SDLK_SLASH)
        out = shift ? '?' : '/';
    else if (key == SDLK_KP_0)
        out = '0';
    else if (key >= SDLK_KP_1 && key <= SDLK_KP_9)
        out = (char)('0' + (key - SDLK_KP_1 + 1));
    else if (key == SDLK_KP_PERIOD)
        out = '.';
    else if (key == SDLK_KP_DIVIDE)
        out = '/';
    else if (key == SDLK_KP_MULTIPLY)
        out = '*';
    else if (key == SDLK_KP_MINUS)
        out = '-';
    else if (key == SDLK_KP_PLUS)
        out = '+';
    else
        return false;

    if (!out)
        return false;
    dest[0] = out;
    dest[1] = 0;
    return true;
}

#endif // !_WIN32
