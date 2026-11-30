// MemProcFS VMMDLL Header - Minimal Required Declarations
// Place vmm.dll, leechcore.dll in the same folder as your exe
// Full header available at: https://github.com/ufrisk/MemProcFS

#pragma once
#include <Windows.h>

typedef ULONG64 QWORD;

#define VMMDLL_FLAG_NOCACHE                     0x0001
#define VMMDLL_FLAG_ZEROPAD_ON_FAIL            0x0002
#define VMMDLL_FLAG_FORCECACHE_READ            0x0008
#define VMMDLL_FLAG_NOPAGING                   0x0010
#define VMMDLL_FLAG_NO_PREDICTIVE_READ         0x0020

typedef LPVOID VMM_HANDLE;
typedef LPVOID VMMDLL_SCATTER_HANDLE;

// Process Information Structure
typedef struct tdVMMDLL_PROCESS_INFORMATION {
    DWORD dwPID;
    DWORD dwState;
    CHAR szName[16];
    CHAR szNameLong[64];
    QWORD paDTB;
    QWORD paDTB_UserOpt;
    union {
        QWORD vaEPROCESS;
        QWORD vaPEB;
    };
    BOOL fUserOnly;
    BOOL fWow64;
    DWORD dwSessionId;
    QWORD qwLUID;
    CHAR szSID[MAX_PATH];
    DWORD IntegrityLevel;
} VMMDLL_PROCESS_INFORMATION, *PVMMDLL_PROCESS_INFORMATION;

// Module Information Structure
typedef struct tdVMMDLL_MAP_MODULEENTRY {
    QWORD vaBase;
    QWORD vaEntry;
    DWORD cbImageSize;
    BOOL  fWoW64;
    CHAR  uszText[32];
    CHAR  uszFullName[256];
    DWORD tp;
    DWORD cbFileSizeRaw;
    DWORD cSection;
    DWORD cEAT;
    DWORD cIAT;
} VMMDLL_MAP_MODULEENTRY, *PVMMDLL_MAP_MODULEENTRY;

#ifdef __cplusplus
extern "C" {
#endif

// Initialize MemProcFS
VMM_HANDLE VMMDLL_Initialize(
    _In_ DWORD argc,
    _In_ LPCSTR argv[]
);

// Close MemProcFS
VOID VMMDLL_Close(
    _In_ VMM_HANDLE hVMM
);

// Get PID from process name
BOOL VMMDLL_PidGetFromName(
    _In_ VMM_HANDLE hVMM,
    _In_ LPCSTR szProcName,
    _Out_ PDWORD pdwPID
);

// Get module base address
BOOL VMMDLL_ProcessGetModuleBaseU(
    _In_ VMM_HANDLE hVMM,
    _In_ DWORD dwPID,
    _In_ LPCSTR uszModuleName,
    _Out_ PULONG64 pvaModuleBase
);
#define VMMDLL_ProcessGetModuleBase VMMDLL_ProcessGetModuleBaseU

// Read virtual memory
BOOL VMMDLL_MemReadEx(
    _In_ VMM_HANDLE hVMM,
    _In_ DWORD dwPID,
    _In_ QWORD qwVA,
    _Out_ PBYTE pb,
    _In_ DWORD cb,
    _Out_opt_ PDWORD pcbReadOpt,
    _In_ QWORD flags
);

// Write virtual memory (NOT RECOMMENDED FOR READ-ONLY CHEATS)
BOOL VMMDLL_MemWrite(
    _In_ VMM_HANDLE hVMM,
    _In_ DWORD dwPID,
    _In_ QWORD qwVA,
    _In_ PBYTE pb,
    _In_ DWORD cb
);

// Scatter Read Functions - CRITICAL FOR PERFORMANCE
VMMDLL_SCATTER_HANDLE VMMDLL_Scatter_Initialize(
    _In_ VMM_HANDLE hVMM,
    _In_ DWORD dwPID,
    _In_ DWORD flags
);

BOOL VMMDLL_Scatter_Prepare(
    _In_ VMMDLL_SCATTER_HANDLE hS,
    _In_ QWORD va,
    _In_ DWORD cb
);

BOOL VMMDLL_Scatter_PrepareEx(
    _In_ VMMDLL_SCATTER_HANDLE hS,
    _In_ QWORD va,
    _In_ DWORD cb,
    _Out_opt_ PBYTE pb,
    _Out_opt_ PDWORD pcbRead
);

BOOL VMMDLL_Scatter_Execute(
    _In_ VMMDLL_SCATTER_HANDLE hS
);

BOOL VMMDLL_Scatter_ExecuteRead(
    _In_ VMMDLL_SCATTER_HANDLE hS
);

BOOL VMMDLL_Scatter_Read(
    _In_ VMMDLL_SCATTER_HANDLE hS,
    _In_ QWORD va,
    _In_ DWORD cb,
    _Out_ PBYTE pb,
    _Out_opt_ PDWORD pcbRead
);

BOOL VMMDLL_Scatter_Clear(
    _In_ VMMDLL_SCATTER_HANDLE hS,
    _In_ DWORD dwPID,
    _In_ DWORD flags
);

VOID VMMDLL_Scatter_CloseHandle(
    _In_ VMMDLL_SCATTER_HANDLE hS
);

#ifdef __cplusplus
}
#endif

