#include "includes.hpp"
#include "../offsets.hpp"

// ================================================================
// DMA-OPTIMIZED CACHE SYSTEM
// ================================================================
// This system uses scatter reads to minimize DMA transactions
// Read pattern: Queue ALL addresses -> Execute ONCE -> Parse results
// ================================================================

uint64_t c_cache::read_and_decrypt_gamemanager()
{
    // Step 1: Read encrypted pointer from static offset
    uint64_t encrypted_ptr = driver.read<uint64_t>(driver.process_base + offsets::GAMEMANAGER_OFFSET);
    
    if (encrypted_ptr == 0)
    {
        return 0;
    }

    // Step 2: Decrypt using XOR + Rotation
    uint64_t decrypted = decryption::decrypt_gamemanager(encrypted_ptr);

    // Step 3: Validate decrypted address
    if (!decryption::is_valid_decrypted_address(decrypted))
    {
        // Try alternative decryption (ROR instead of ROL)
        decrypted = decryption::decrypt_gamemanager_ror(encrypted_ptr);
        
        if (!decryption::is_valid_decrypted_address(decrypted))
        {
            std::cout << "[CACHE] Invalid GameManager address after decryption!" << std::endl;
            std::cout << "  Encrypted: 0x" << std::hex << encrypted_ptr << std::endl;
            std::cout << "  Decrypted: 0x" << decrypted << std::dec << std::endl;
            std::cout << "  -> Update XOR key and rotation in offsets.hpp!" << std::endl;
            return 0;
        }
    }

    return decrypted;
}

void c_cache::update_gamemanager()
{
    gamemanager_address = read_and_decrypt_gamemanager();
    gamemanager_valid = (gamemanager_address != 0);

    if (!gamemanager_valid)
    {
        std::cout << "[CACHE] GameManager not available" << std::endl;
    }
}

void c_cache::update_entities_scatter()
{
    if (!gamemanager_valid || gamemanager_address == 0)
    {
        return;
    }

    // ================================================================
    // SCATTER READ PATTERN - LAYER 1: Get EntityList Info
    // ================================================================
    
    auto scatter_handle = driver.create_scatter_handle();
    if (!scatter_handle)
    {
        std::cout << "[CACHE] Failed to create scatter handle!" << std::endl;
        return;
    }

    uint64_t entitylist_ptr = 0;
    int entity_count = 0;

    // Prepare reads for EntityList pointer and count
    VMMDLL_Scatter_PrepareEx(
        scatter_handle,
        gamemanager_address + offsets::GAMEMANAGER_ENTITYLIST,
        sizeof(uint64_t),
        (PBYTE)&entitylist_ptr,
        nullptr
    );

    VMMDLL_Scatter_PrepareEx(
        scatter_handle,
        gamemanager_address + offsets::GAMEMANAGER_ENTITYCOUNT,
        sizeof(int),
        (PBYTE)&entity_count,
        nullptr
    );

    // Execute first scatter read
    driver.execute_scatter_read(scatter_handle);
    driver.close_scatter_handle(scatter_handle);

    // Validate results
    if (entitylist_ptr == 0 || entity_count <= 0 || entity_count > 100)
    {
        // Invalid data - might need to update offsets
        return;
    }

    // ================================================================
    // SCATTER READ PATTERN - LAYER 2: Get Entity Pointers
    // ================================================================
    
    std::vector<uint64_t> entity_addresses(entity_count);
    
    scatter_handle = driver.create_scatter_handle();
    if (!scatter_handle)
    {
        return;
    }

    // Queue all entity pointer reads
    for (int i = 0; i < entity_count; i++)
    {
        uint64_t entity_ptr_address = entitylist_ptr + (i * offsets::ENTITY_ARRAY_STRIDE);
        
        VMMDLL_Scatter_PrepareEx(
            scatter_handle,
            entity_ptr_address,
            sizeof(uint64_t),
            (PBYTE)&entity_addresses[i],
            nullptr
        );
    }

    // Execute second scatter read (gets all entity pointers at once)
    driver.execute_scatter_read(scatter_handle);
    driver.close_scatter_handle(scatter_handle);

    // ================================================================
    // SCATTER READ PATTERN - LAYER 3: Get Entity Data (Optimized)
    // ================================================================
    // For full entity data, you would do another scatter pass here
    // For now, we just store the valid entity pointers
    // The rendering thread will read detailed data as needed
    // ================================================================

    std::vector<c_actor*> temp_list;
    
    for (uint64_t entity_addr : entity_addresses)
    {
        // Basic validation
        if (entity_addr == 0 || !driver.is_valid_address(entity_addr))
            continue;

        // Store as actor pointer (will be read in detail during render)
        c_actor* actor = reinterpret_cast<c_actor*>(entity_addr);
        temp_list.push_back(actor);
    }

    // Update actor list
    actor_list = temp_list;
}

void c_cache::update_camera()
{
    // Camera pointer reading strategy:
    // Option 1: Find camera through entity list (if camera is an entity)
    // Option 2: Find static camera pointer offset (needs analysis)
    // Option 3: Scan for camera signature in memory
    
    // TODO: Implement camera pointer acquisition
    // For now, this is a placeholder
    // You'll need to find the camera pointer location using DMA Cheat Engine
    
    // Placeholder: Try to read from a potential camera offset (UPDATE THIS!)
    constexpr uint64_t CAMERA_OFFSET = 0x0; // TODO: Find this offset!
    
    if (CAMERA_OFFSET != 0)
    {
        uint64_t camera_addr = driver.read<uint64_t>(driver.process_base + CAMERA_OFFSET);
        
        if (camera_addr != 0 && driver.is_valid_address(camera_addr))
        {
            camera = reinterpret_cast<c_camera*>(camera_addr);
        }
    }
}

void c_cache::clear_invalid_actors()
{
    // Remove any invalid actors from the list
    actor_list.erase(
        std::remove_if(
            actor_list.begin(),
            actor_list.end(),
            [](c_actor* actor) {
                if (!actor)
                    return true;
                
                uint64_t addr = reinterpret_cast<uint64_t>(actor);
                return !driver.is_valid_address(addr);
            }
        ),
        actor_list.end()
    );
}

void c_cache::setup_cache()
{
    std::cout << "[CACHE] Starting DMA cache system..." << std::endl;
    std::cout << "[CACHE] Read-only mode - No memory writes!" << std::endl;

    // Initial GameManager acquisition
    update_gamemanager();

    if (!gamemanager_valid)
    {
        std::cout << "[CACHE] WARNING: GameManager not found!" << std::endl;
        std::cout << "[CACHE] Please update offsets and decryption keys!" << std::endl;
    }

    // Main cache loop
    while (true)
    {
        // Update GameManager (every 1000ms - it shouldn't change often)
        static auto last_gm_update = std::chrono::steady_clock::now();
        auto now = std::chrono::steady_clock::now();
        
        if (std::chrono::duration_cast<std::chrono::milliseconds>(now - last_gm_update).count() > 1000)
        {
            update_gamemanager();
            last_gm_update = now;
        }

        // Update entities (every frame)
        if (gamemanager_valid)
        {
            update_entities_scatter();
            update_camera();
        }

        // Cleanup invalid actors
        clear_invalid_actors();

        // Small sleep to prevent CPU thrashing (adjust based on performance needs)
        std::this_thread::sleep_for(std::chrono::milliseconds(10));
    }
}
