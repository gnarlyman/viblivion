// The DirectInput 8 names OBSE's input hooks use, on POSIX. Values and layouts follow the Windows SDK header.
#ifndef PORT_POSIX_DINPUT_H
#define PORT_POSIX_DINPUT_H

#include "Port/Win32Compat.h"

typedef struct _DIMOUSESTATE2
{
    LONG lX, lY, lZ;
    BYTE rgbButtons[8];
} DIMOUSESTATE2, *LPDIMOUSESTATE2;

typedef struct DIDEVICEOBJECTDATA
{
    DWORD dwOfs;
    DWORD dwData;
    DWORD dwTimeStamp;
    DWORD dwSequence;
    UINT_PTR uAppData;
} DIDEVICEOBJECTDATA, *LPDIDEVICEOBJECTDATA;

#define DIK_ESCAPE 0x01
#define DIK_1 0x02
#define DIK_2 0x03
#define DIK_3 0x04
#define DIK_4 0x05
#define DIK_5 0x06
#define DIK_BACK 0x0E
#define DIK_TAB 0x0F
#define DIK_W 0x11
#define DIK_R 0x13
#define DIK_RETURN 0x1C
#define DIK_LCONTROL 0x1D
#define DIK_A 0x1E
#define DIK_S 0x1F
#define DIK_D 0x20
#define DIK_L 0x26
#define DIK_GRAVE 0x29
#define DIK_LSHIFT 0x2A
#define DIK_C 0x2E
#define DIK_RSHIFT 0x36
#define DIK_RCONTROL 0x9D
#define DIK_HOME 0xC7
#define DIK_UP 0xC8
#define DIK_LEFT 0xCB
#define DIK_RIGHT 0xCD
#define DIK_END 0xCF
#define DIK_DOWN 0xD0
#define DIK_DELETE 0xD3

#endif
