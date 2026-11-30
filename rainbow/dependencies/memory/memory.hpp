#pragma once
#include "../dmalib/vmmdll.h"
#include <iostream>
#include <vector>
#include <unordered_map>

// Scatter Read Request Structure
struct ScatterReadRequest
{
    uint64_t address;
    void* buffer;
    size_t size;
    bool success;
};

class c_dma_memory
{
public:
    VMM_HANDLE vmm_handle = nullptr;
    unsigned long process_id = 0;
    unsigned long long process_base = 0;

    // Initialize DMA
    bool initialize();
    
    // Cleanup
    void shutdown();

    // Process Operations
    bool attach_to_process(const char* process_name);
    bool get_module_base(const char* module_name = nullptr);

    // Single Read (Use sparingly - prefer scatter reads!)
    template <typename T>
    T read(uint64_t address)
    {
        T buffer{};
        DWORD bytes_read = 0;
        
        if (!vmm_handle || !process_id)
            return buffer;

        VMMDLL_MemReadEx(
            vmm_handle,
            process_id,
            address,
            (PBYTE)&buffer,
            sizeof(T),
            &bytes_read,
            VMMDLL_FLAG_NOCACHE
        );

        return buffer;
    }

    // Scatter Read API - HIGH PERFORMANCE
    VMMDLL_SCATTER_HANDLE create_scatter_handle();
    void close_scatter_handle(VMMDLL_SCATTER_HANDLE handle);
    
    bool add_scatter_read(VMMDLL_SCATTER_HANDLE handle, uint64_t address, size_t size);
    bool execute_scatter_read(VMMDLL_SCATTER_HANDLE handle);
    bool read_scatter_result(VMMDLL_SCATTER_HANDLE handle, uint64_t address, void* buffer, size_t size);

    // Batch Scatter Read - Simplified API
    template <typename T>
    std::vector<T> read_scatter_batch(const std::vector<uint64_t>& addresses)
    {
        std::vector<T> results(addresses.size());
        
        if (!vmm_handle || !process_id || addresses.empty())
            return results;

        auto scatter_handle = create_scatter_handle();
        if (!scatter_handle)
            return results;

        // Prepare all reads
        for (size_t i = 0; i < addresses.size(); i++)
        {
            VMMDLL_Scatter_PrepareEx(
                scatter_handle,
                addresses[i],
                sizeof(T),
                (PBYTE)&results[i],
                nullptr
            );
        }

        // Execute in one DMA transaction
        execute_scatter_read(scatter_handle);

        close_scatter_handle(scatter_handle);
        return results;
    }

    // Address Validation
    bool is_valid_address(uint64_t address);

private:
    bool load_vmm_library();
};

inline c_dma_memory driver;
