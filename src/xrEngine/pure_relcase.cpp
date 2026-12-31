#include "stdafx.h"
#include "pure_relcase.h"
#include "xr_object_list.h"
#include "IGame_Level.h"

void pure_relcase_register(xr_delegate<void(CObject*)> cb, int* id)
{
    R_ASSERT(g_pGameLevel);
    g_pGameLevel->Objects.relcase_register(CObjectList::RELCASE_CALLBACK(cb), id);
}

void pure_relcase_unregister(int* id)
{
    R_ASSERT(g_pGameLevel);
    g_pGameLevel->Objects.relcase_unregister(id);
}

void pure_relcase_visual_register(xr_delegate<void(CObject*)> cb, int* id)
{
    R_ASSERT(g_pGameLevel);
    g_pGameLevel->Objects.relcase_visual_register(CObjectList::RELCASE_CALLBACK(cb), id);
}

void pure_relcase_visual_unregister(int* id)
{
    R_ASSERT(g_pGameLevel);
    g_pGameLevel->Objects.relcase_visual_unregister(id);
}

pure_relcase::~pure_relcase()
{
    if (g_pGameLevel)
        g_pGameLevel->Objects.relcase_unregister(&m_ID);
}

pure_relcase_visual::~pure_relcase_visual()
{
    if (g_pGameLevel)
        g_pGameLevel->Objects.relcase_visual_unregister(&m_ID);
}
