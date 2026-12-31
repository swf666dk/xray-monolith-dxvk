#pragma once
// Stubs for FSR3 / NVIDIA Streamline wrappers on Linux/DXVK.
// The real implementations depend on Windows-only SDK binaries.
class FSR3Wrapper
{
public:
    void InitFSR3()
    {
    }
    void DispatchUpscale()
    {
    }
    void Destroy()
    {
    }
    ~FSR3Wrapper()
    {
    }
    int FSR3publicid = 0;
    bool IsAvailable() const
    {
        return false;
    }

private:
    bool m_bFsrInit = false;
};

class SLWrapper
{
public:
    void SL_Init()
    {
    }
    void SL_Reflex_Init()
    {
    }
    void SL_DLSS_Init()
    {
    }
    void SL_DLSS_Evaluate()
    {
    }
    void SL_Shutdown();
    ~SLWrapper()
    {
    }
    int NGXpublicid = 0;
    bool SL_Available() const
    {
        return false;
    }
    bool SL_DLSS_Available() const
    {
        return false;
    }
    bool SL_Reflex_Available() const
    {
        return false;
    }
    void Update_DLSSOptions();

private:
    bool m_SLInit = false;
    bool m_bDlssInit = false;
    bool m_bReflexInit = false;
};

extern FSR3Wrapper g_FSR3Wrapper;
extern SLWrapper g_SLWrapper;
