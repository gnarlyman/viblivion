// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiAnimation/NiBoneLODController.inl).
#include "Gamebryo2.0/CORELIBS/NiMain/NiNode.h"
// Inline functions of NiBoneLODController.h; included at the end of it, like Gamebryo's NiBoneLODController.inl.

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int NiBoneLODController::GetBoneLOD() const
{
    return m_iLOD;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline unsigned int NiBoneLODController::GetNumberOfBoneLODs() const
{
    return m_uiNumLODs;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline int NiBoneLODController::GetGlobalLOD() 
{
    return ms_iGlobalLOD;
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
inline void NiBoneLODController::SetGlobalLOD(int iLevel)
{
    ms_iGlobalLOD = iLevel;
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006EA160 XB1.2.1 0x82692B90 PC1.2 0x00984FF0 PC1.1 0x00789EE0 PC1.0 0x0078A160 XB1.0 ?.
inline NiBoneLODController::~NiBoneLODController()
{
    CleanUp();
}

// Args src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E8D00 XB1.2.1 0x82691898 PC1.2 0x00983B90 PC1.1 0x00788960 PC1.0 0x00788BE0 XB1.0 ?.
inline NiBoneLODController::NiBoneLODController() : m_iLOD(-1), m_uiNumLODs(0)
{
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x006E93E0 XB1.2.1 ? PC1.2 0x00984270 PC1.1 0x00789010 PC1.0 0x00789290 XB1.0 ?.
inline void NiBoneLODController::Update(NiTime fTime)
{
    if (ms_iGlobalLOD != -1 && ms_iGlobalLOD != m_iLOD)
    {
        int iNewLOD = ms_iGlobalLOD;
        if (ms_iGlobalLOD > (int) m_uiNumLODs)
            iNewLOD = m_uiNumLODs - 1;
            
        if (iNewLOD != m_iLOD)
            SetBoneLOD(iNewLOD);
    }
}

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 0x006E8DA0 XB1.2.1 ? PC1.2 0x00983C30 PC1.1 0x00788A00 PC1.0 0x00788C80 XB1.0 ?.
inline bool NiBoneLODController::TargetIsRequiredType() const
{
    return NiNode::IsKindOf(&NiNode::ms_RTTI, m_pTarget);
}
