#include "includes.hpp"

int main()
{
    SetConsoleTitle("Rainbow Six Siege - DMA External");

    std::cout << "========================================" << std::endl;
    std::cout << "  R6S DMA External - MemProcFS Version" << std::endl;
    std::cout << "  Read-Only | Scatter Optimized" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;

    // ================================================================
    // STEP 1: Initialize DMA
    // ================================================================
    std::cout << "[INIT] Step 1: Initializing DMA..." << std::endl;
    
    if (!driver.initialize())
    {
        std::cout << "[ERROR] DMA initialization failed!" << std::endl;
        std::cout << std::endl;
        std::cout << "Troubleshooting:" << std::endl;
        std::cout << "1. Make sure vmm.dll and leechcore.dll are in the exe folder" << std::endl;
        std::cout << "2. Check DMA card connection and drivers" << std::endl;
        std::cout << "3. Verify FPGA firmware is loaded" << std::endl;
        std::cout << "4. Try running as Administrator" << std::endl;
        std::cout << std::endl;
        std::cout << "Press Enter to exit..." << std::endl;
        std::cin.get();
        return 1;
    }

    std::cout << "[SUCCESS] DMA initialized!" << std::endl;
    std::cout << std::endl;

    // ================================================================
    // STEP 2: Attach to Process
    // ================================================================
    std::cout << "[INIT] Step 2: Attaching to RainbowSix.exe..." << std::endl;
    
    if (!driver.attach_to_process("RainbowSix.exe"))
    {
        std::cout << "[ERROR] Failed to attach to process!" << std::endl;
        std::cout << std::endl;
        std::cout << "Troubleshooting:" << std::endl;
        std::cout << "1. Make sure Rainbow Six Siege is running" << std::endl;
        std::cout << "2. For testing, launch with: /belaunch -be (BattlEye disabled)" << std::endl;
        std::cout << "3. Check if process name is correct (case sensitive)" << std::endl;
        std::cout << std::endl;
        
        driver.shutdown();
        std::cout << "Press Enter to exit..." << std::endl;
        std::cin.get();
        return 1;
    }

    std::cout << "[SUCCESS] Process attached! PID: " << driver.process_id << std::endl;
    std::cout << std::endl;

    // ================================================================
    // STEP 3: Get Module Base
    // ================================================================
    std::cout << "[INIT] Step 3: Getting module base address..." << std::endl;
    
    if (!driver.get_module_base("RainbowSix.exe"))
    {
        std::cout << "[ERROR] Failed to get module base!" << std::endl;
        
        driver.shutdown();
        std::cout << "Press Enter to exit..." << std::endl;
        std::cin.get();
        return 1;
    }

    std::cout << "[SUCCESS] Base address: 0x" << std::hex << driver.process_base << std::dec << std::endl;
    std::cout << std::endl;

    // ================================================================
    // STEP 4: Setup Overlay
    // ================================================================
    std::cout << "[INIT] Step 4: Setting up overlay..." << std::endl;
    
    overlay.setup_overlay();
    
    std::cout << "[SUCCESS] Overlay ready!" << std::endl;
    std::cout << std::endl;

    // ================================================================
    // STEP 5: Start Cache Thread
    // ================================================================
    std::cout << "[INIT] Step 5: Starting cache system..." << std::endl;
    std::cout << "  -> Using scatter reads for optimization" << std::endl;
    std::cout << "  -> No memory writes (read-only mode)" << std::endl;
    std::cout << std::endl;
    
    std::thread cache_thread(cache.setup_cache);
    cache_thread.detach();

    // ================================================================
    // STEP 6: Start Render Thread
    // ================================================================
    std::cout << "[INIT] Step 6: Starting render thread..." << std::endl;
    
    std::thread overlay_thread(overlay.setup_render);
    overlay_thread.detach();

    std::cout << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "  All systems operational!" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;
    std::cout << "IMPORTANT NOTES:" << std::endl;
    std::cout << "- If you see no entities, update offsets in offsets.hpp" << std::endl;
    std::cout << "- Use DMA Cheat Engine to find GameManager decryption keys" << std::endl;
    std::cout << "- This is READ-ONLY mode - no memory writes!" << std::endl;
    std::cout << std::endl;
    std::cout << "Press Enter to exit..." << std::endl;

    std::cin.get();

    // Cleanup
    driver.shutdown();
    
    return 0;
}
