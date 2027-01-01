// File src: OR PDB (W:/Altar/Oblivion/Sources/Gamebryo2.0/CORELIBS/NiMain/NiSmartPointer.h).
#ifndef GAMEBRYO_NISMARTPOINTER_H
#define GAMEBRYO_NISMARTPOINTER_H

#include "Gamebryo2.0/CORELIBS/NiSystem/NiSystem.h"
#ifdef VIBLIVION
#include "Port/Win32.h"
#endif

#define NiSmartPointerCast(type, smartptr) ((type*) (void*) (smartptr))

// Type location src: inferred.
struct NiPointerNoInitTag {};
static const NiPointerNoInitTag NiPointerNoInit = {};

// Gamebryo 2.0 intrusive smart pointer over NiRefObject-derived types.
// Type location src: OR PDB.
// CLASS NiPointer. Name src: Gamebryo 1.2.2.6
template <class T>
class NiPointer
{
public:
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPointer(T* pObject = 0)
    {
        m_pObject = pObject;
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    explicit NiPointer(NiPointerNoInitTag)
    {
    }

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    ~NiPointer()
    {
        if (m_pObject)
            m_pObject->DecRefCount();
    }

    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPointer(const NiPointer<T>& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
            m_pObject->IncRefCount();
    }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPointer<T>& operator=(T* pObject)
    {
#ifdef VIBLIVION
        if (m_pObject != pObject)
        {
            if (pObject)
                pObject->IncRefCount();
            T* pOld = (T*)InterlockedExchangePointer((void* volatile*)&m_pObject, pObject);
            if (pOld)
                pOld->DecRefCount();
        }
#else
        if (m_pObject != pObject)
        {
            if (m_pObject)
                m_pObject->DecRefCount();
            m_pObject = pObject;
            if (m_pObject)
                m_pObject->IncRefCount();
        }
#endif
        return *this;
    }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    operator T*() const { return m_pObject; }
    // Name src: inferred.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    T* GetPointer() const { return m_pObject; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool operator==(const NiPointer<T>& other) const { return m_pObject == other.m_pObject; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool operator!=(const NiPointer<T>& other) const { return m_pObject != other.m_pObject; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool operator==(T* object) const { return m_pObject == object; }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    bool operator!=(T* object) const { return m_pObject != object; }

    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    NiPointer<T>& operator=(const NiPointer<T>& other)
    {
#ifdef VIBLIVION
        T* pNew = other.m_pObject;
        if (m_pObject != pNew)
        {
            if (pNew)
                pNew->IncRefCount();
            T* pOld = (T*)InterlockedExchangePointer((void* volatile*)&m_pObject, pNew);
            if (pOld)
                pOld->DecRefCount();
        }
#else
        if (m_pObject != other.m_pObject)
        {
            if (m_pObject)
                m_pObject->DecRefCount();
            m_pObject = other.m_pObject;
            if (m_pObject)
                m_pObject->IncRefCount();
        }
#endif
        return *this;
    }
    // Name src: Gamebryo 1.2.2.6.
    // FUNCTION PC1.2.1 INLINEE XB1.2.1 ? PC1.2 INLINEE PC1.1 INLINEE PC1.0 INLINEE XB1.0 ?.
    T* operator->() const { return m_pObject; }

    T* m_pObject;  // Name src: Gamebryo 1.2.2.6
};

#endif
