#include "includes.hpp"

// ================================================================
// DMA Memory Handler - MemProcFS Implementation
// ================================================================
// IMPORTANT: Place vmm.dll and leechcore.dll in the same folder as your exe!
// These DLLs are loaded dynamically at runtime.
// No .lib files are needed for basic MemProcFS operations.
// ================================================================

bool c_dma_memory::initialize()
{
    std::cout << "[DMA] Initializing MemProcFS..." << std::endl;

    // Initialize MemProcFS with default device
    // For FPGA devices, you may need: "-device", "fpga://algo=0"
    const char* args[] = { "", "-device", "fpga://algo=0" };
    
    vmm_handle = VMMDLL_Initialize(3, args);

    if (!vmm_handle)
    {
        std::cout << "[DMA] Failed to initialize VMMDLL! Check:" << std::endl;
        std::cout << "  - vmm.dll and leechcore.dll are in the same folder as exe" << std::endl;
        std::cout << "  - DMA card is connected and drivers installed" << std::endl;
        std::cout << "  - Firmware is loaded properly" << std::endl;
        return false;
    }

    std::cout << "[DMA] MemProcFS initialized successfully!" << std::endl;
    return true;
}

void c_dma_memory::shutdown()
{
    if (vmm_handle)
    {
        VMMDLL_Close(vmm_handle);
        vmm_handle = nullptr;
        std::cout << "[DMA] Shutdown complete." << std::endl;
    }
}

bool c_dma_memory::attach_to_process(const char* process_name)
{
    if (!vmm_handle)
    {
        std::cout << "[DMA] VMM not initialized!" << std::endl;
        return false;
    }

    DWORD pid = 0;
    if (!VMMDLL_PidGetFromName(vmm_handle, process_name, &pid))
    {
        std::cout << "[DMA] Failed to find process: " << process_name << std::endl;
        std::cout << "  - Make sure the game is running" << std::endl;
        std::cout << "  - Check process name is correct (case sensitive)" << std::endl;
        return false;
    }

    process_id = pid;
    std::cout << "[DMA] Attached to " << process_name << " (PID: " << pid << ")" << std::endl;
    return true;
}

bool c_dma_memory::get_module_base(const char* module_name)
{
    if (!vmm_handle || !process_id)
    {
        std::cout << "[DMA] Process not attached!" << std::endl;
        return false;
    }

    // If no module name specified, get main executable base
    const char* target_module = module_name ? module_name : "RainbowSix.exe";

    ULONG64 base = 0;
    if (!VMMDLL_ProcessGetModuleBase(vmm_handle, process_id, target_module, &base))
    {
        std::cout << "[DMA] Failed to get module base for: " << target_module << std::endl;
        return false;
    }

    process_base = base;
    std::cout << "[DMA] Module base: 0x" << std::hex << base << std::dec << std::endl;
    return true;
}

VMMDLL_SCATTER_HANDLE c_dma_memory::create_scatter_handle()
{
    if (!vmm_handle || !process_id)
        return nullptr;

    return VMMDLL_Scatter_Initialize(
        vmm_handle,
        process_id,
        VMMDLL_FLAG_NOCACHE
    );
}

void c_dma_memory::close_scatter_handle(VMMDLL_SCATTER_HANDLE handle)
{
    if (handle)
    {
        VMMDLL_Scatter_CloseHandle(handle);
    }
}

bool c_dma_memory::add_scatter_read(VMMDLL_SCATTER_HANDLE handle, uint64_t address, size_t size)
{
    if (!handle)
        return false;

    return VMMDLL_Scatter_Prepare(handle, address, (DWORD)size);
}

bool c_dma_memory::execute_scatter_read(VMMDLL_SCATTER_HANDLE handle)
{
    if (!handle)
        return false;

    return VMMDLL_Scatter_ExecuteRead(handle);
}

bool c_dma_memory::read_scatter_result(VMMDLL_SCATTER_HANDLE handle, uint64_t address, void* buffer, size_t size)
{
    if (!handle || !buffer)
        return false;

    DWORD bytes_read = 0;
    return VMMDLL_Scatter_Read(handle, address, (DWORD)size, (PBYTE)buffer, &bytes_read);
}

bool c_dma_memory::is_valid_address(uint64_t address)
{
    // Basic address validation
    // Usermode addresses are typically in range 0x00000000'00000000 - 0x00007FFF'FFFFFFFF
    if (address < 0x10000 || address > 0x7FFFFFFFFFFF)
        return false;

    return true;
}
