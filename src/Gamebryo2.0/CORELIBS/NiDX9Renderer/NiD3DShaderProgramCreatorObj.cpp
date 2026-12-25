// File src: Gamebryo 1.2.2.6 (CoreLibs/NiDX9Renderer/NiD3DShaderProgramCreatorObj.cpp).
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DRendererPCH.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShader.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgramCreator.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgramCreatorObj.h"
#include "Gamebryo2.0/CORELIBS/NiDX9Renderer/NiD3DShaderProgramFactory.h"
#include "Gamebryo2.0/CORELIBS/NiMain/Win32/NiShaderFactory.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTMapBase.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerAllocator.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTPointerMap.h"
#include "Gamebryo2.0/CORELIBS/NiMain/NiTStringMap.h"
#include "SDK/BSMemory/MemoryHeap.h"
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <windows.h>
#ifdef VIBLIVION
#include "Port/Platform.h"
#endif

// Name src: Gamebryo 1.2.2.6.
// FUNCTION PC1.2.1 F0x0077BD50 XB1.2.1 ? PC1.2 F0x008BB520 PC1.1 0x006E0AD0 PC1.0 0x006E0B20 XB1.0 ?.
// FUNCTION PC1.2.1 0x007823C0 XB1.2.1 0x825E6FD8 PC1.2 0x008C3470 PC1.1 0x006E7120 PC1.0 0x006E7280 XB1.0 ?.
bool NiD3DShaderProgramCreatorObj::LoadShaderCodeFromFile(
    const char* pcFileName, void*& pvCode, UInt32& codeSize, void*& pvConstantData,
    UInt32& constantSize)
{
    pvCode = 0;
    codeSize = 0;
    pvConstantData = 0;
    constantSize = 0;
    if (!pcFileName || !pcFileName[0])
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Invalid shader file name\n");
        return false;
    }

    char acShaderPath[260];
    if (!NiD3DShaderProgramFactory::ResolveShaderFileName(pcFileName, acShaderPath, sizeof(acShaderPath)))
    {
        // Can't resolve the shader!
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Failed to find shader program file %s\n", pcFileName);
        return false;
    }

#ifdef VIBLIVION
    // A compiled shader may ship inside a mod folder, and on Windows CreateFileA is the real call.
    HANDLE file = CreateFileA(port::ResolveReadPathTemp(acShaderPath), GENERIC_READ, FILE_SHARE_READ, 0,
        OPEN_EXISTING, 0, 0);
#else
    HANDLE file = CreateFileA(acShaderPath, GENERIC_READ, FILE_SHARE_READ, 0,
        OPEN_EXISTING, 0, 0);
#endif
    if (file == INVALID_HANDLE_VALUE)
    {
        NiShaderFactory::ReportError(1, 0, "Invalid shader file %s\n", acShaderPath);
        return false;
    }

    DWORD dwSize = GetFileSize(file, 0);
    UInt8* data = new UInt8[dwSize + 4];
    if (!data)
        return false;
    memset(data, 0, dwSize + 4);
    DWORD dwBytesRead;
    ReadFile(file, data, dwSize, &dwBytesRead, 0);
    CloseHandle(file);
    if (dwBytesRead != dwSize)
    {
        delete[] data;
        return false;
    }
    codeSize = dwSize;
    pvCode = data;
    return true;
}

// Name & args & locals src: Gamebryo 1.2.2.6. Body src: Gamebryo 1.2.2.6 (verbatim).
// FUNCTION PC1.2.1 0x00782530 XB1.2.1 0x825E7150 PC1.2 0x008C35E0 PC1.1 0x006E7290 PC1.0 0x006E73F0 XB1.0 ?.
bool NiD3DShaderProgramCreatorObj::LoadShaderCodeFromBuffer(const void* pvBuffer, UInt32 uiBufferSize, void*& pvCode, UInt32& uiCodeSize, void*& pvConstantData, UInt32& uiConstantSize)
{
    pvCode = NULL;
    uiCodeSize = 0;
    pvConstantData = NULL;
    uiConstantSize = 0;

    // Verify the buffer
    if (pvBuffer == NULL || uiBufferSize == 0)
    {
        NiD3DShaderFactory::ReportError(NISHADERERR_UNKNOWN, false, 
            "Invalid shader buffer\n");
        return false;
    }

    pvCode = new BYTE[uiBufferSize];
    memcpy(pvCode, pvBuffer, uiBufferSize);
    uiCodeSize = uiBufferSize;

    return true;
}
