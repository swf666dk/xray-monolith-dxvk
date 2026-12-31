#ifndef pure_relcaseH
#define pure_relcaseH

#include "../xrCore/xr_delegate.h"

class CObject;

// Registration helpers implemented in pure_relcase.cpp (avoids pulling
// CObjectList / IGame_Level definitions into every header that uses these mixins).
void pure_relcase_register(xr_delegate<void(CObject*)> cb, int* id);
void pure_relcase_unregister(int* id);
void pure_relcase_visual_register(xr_delegate<void(CObject*)> cb, int* id);
void pure_relcase_visual_unregister(int* id);

class ENGINE_API pure_relcase
{
private:
    int m_ID;

public:
    template <typename class_type>
    pure_relcase(class_type* self, void (xr_stdcall class_type::*function_to_bind)(CObject*))
    {
        pure_relcase_register(
            xr_delegate<void(CObject*)>(self, function_to_bind),
            &m_ID);
    }

    virtual ~pure_relcase();
};

class ENGINE_API pure_relcase_visual
{
private:
    int m_ID;

public:
    template <typename class_type>
    pure_relcase_visual(class_type* self, void (xr_stdcall class_type::*function_to_bind)(CObject*))
    {
        pure_relcase_visual_register(
            xr_delegate<void(CObject*)>(self, function_to_bind),
            &m_ID);
    }

    virtual ~pure_relcase_visual();
};

#endif
