#pragma once
#include <cstdint>
#include <intrin.h>

// ================================================================
// Rainbow Six Siege - Year 9 Season 4 Offsets
// ================================================================
// IMPORTANT: These are PLACEHOLDER values!
// You MUST update these using DMA Cheat Engine following the guide:
//
// 1. Launch R6S with /belaunch -be (BattlEye Disabled)
// 2. Start Offline Custom Game
// 3. In DMA Cheat Engine:
//    - Scan for "Round Timer" or your "Z-Coordinate"
//    - Right-click -> "Find what accesses this address"
//    - Trace back the assembly to find XOR key and rotation
//
// ================================================================

namespace offsets
{
    // ================================================================
    // GAME MANAGER DECRYPTION
    // ================================================================
    // TODO: Update these values after analysis!
    // The GameManager pointer is encrypted. Find these in assembly:
    //   - Look for XOR instruction with a large 64-bit constant
    //   - Look for ROL/ROR instruction with a small rotation value
    
    inline constexpr uint64_t GAMEMANAGER_OFFSET = 0x5000000;  // Base + this = encrypted pointer
    inline constexpr uint64_t GAMEMANAGER_XOR_KEY = 0x0123456789ABCDEF; // UPDATE THIS!
    inline constexpr int GAMEMANAGER_ROTATION = 13; // UPDATE THIS! (0-64)

    // ================================================================
    // ENTITY STRUCTURE OFFSETS
    // ================================================================
    // TODO: Update after finding GameManager structure in memory
    
    // GameManager offsets
    inline constexpr uint64_t GAMEMANAGER_ENTITYLIST = 0x1D0;  // Pointer to entity array
    inline constexpr uint64_t GAMEMANAGER_ENTITYCOUNT = 0x1D8; // Number of entities
    
    // Entity array stride
    inline constexpr uint64_t ENTITY_ARRAY_STRIDE = 0x8; // Each pointer is 8 bytes
    
    // ================================================================
    // ACTOR/ENTITY OFFSETS (From classes.cpp - May need updates)
    // ================================================================
    
    // Actor offsets - these seem stable but verify
    inline constexpr uint64_t ACTOR_POSITION = 0x50;        // Vector3 (X, Y, Z)
    inline constexpr uint64_t ACTOR_BOUNDS_MIN = 0x84;      // Vector3 (min bounds)
    inline constexpr uint64_t ACTOR_BOUNDS_MAX = 0x90;      // Vector3 (max bounds)
    inline constexpr uint64_t ACTOR_BITFIELD = 0xB0;        // Status flags
    inline constexpr uint64_t ACTOR_ID = 0x1C;              // Actor ID (for player filtering)
    
    // Pawn offsets (if using Entity -> Pawn structure)
    inline constexpr uint64_t ENTITY_PAWN = 0x20;           // TODO: Verify this offset
    inline constexpr uint64_t PAWN_POSITION = 0x30;         // TODO: Verify this offset
    
    // Team/Replication offsets
    inline constexpr uint64_t ENTITY_REPLICATION = 0x0;     // TODO: Find replication offset
    inline constexpr uint64_t REPLICATION_TEAMID = 0x0;     // TODO: Find team ID offset
    
    // ================================================================
    // CAMERA OFFSETS (From classes.cpp - Should be stable)
    // ================================================================
    
    inline constexpr uint64_t CAMERA_MATRIX = 0x240;        // View matrix (4x4)
    inline constexpr uint64_t CAMERA_RESOLUTION = 0x380;    // Vector2 (width, height)
    inline constexpr uint64_t CAMERA_POSITION = 0x340;      // Vector3 (camera pos)
}

// ================================================================
// DECRYPTION FUNCTIONS
// ================================================================

namespace decryption
{
    // Decrypt GameManager pointer
    inline uint64_t decrypt_gamemanager(uint64_t encrypted_value)
    {
        // Decryption formula: Address = ROL(EncryptedValue XOR Key, Rotation)
        // ROL = Rotate Left
        
        uint64_t xored = encrypted_value ^ offsets::GAMEMANAGER_XOR_KEY;
        uint64_t decrypted = _rotl64(xored, offsets::GAMEMANAGER_ROTATION);
        
        return decrypted;
    }
    
    // Alternative decryption if rotation is ROR (Rotate Right)
    inline uint64_t decrypt_gamemanager_ror(uint64_t encrypted_value)
    {
        uint64_t xored = encrypted_value ^ offsets::GAMEMANAGER_XOR_KEY;
        uint64_t decrypted = _rotr64(xored, offsets::GAMEMANAGER_ROTATION);
        
        return decrypted;
    }
    
    // Helper: Check if decrypted address looks valid
    inline bool is_valid_decrypted_address(uint64_t address)
    {
        // Valid usermode addresses are typically 0x00000000'00010000 - 0x00007FFF'FFFFFFFF
        return (address >= 0x10000 && address <= 0x7FFFFFFFFFFF);
    }
}

// ================================================================
// USAGE GUIDE FOR UPDATING OFFSETS
// ================================================================
//
// Step 1: Find GameManager Encrypted Pointer
// -------------------------------------------
// 1. In DMA Cheat Engine, scan for known value (Round Timer, Z-Coord)
// 2. Find what accesses this address
// 3. Trace back through assembly until you find the GameManager load
// 4. Look for pattern like:
//    mov rax, [RainbowSix.exe + XXXXXXXX]  <- This is GAMEMANAGER_OFFSET
//    xor rax, YYYYYYYYYYYYYYYY             <- This is GAMEMANAGER_XOR_KEY
//    rol rax, ZZ                           <- This is GAMEMANAGER_ROTATION
//
// Step 2: Find EntityList Structure
// ----------------------------------
// 1. Once you have decrypted GameManager, dump its memory region
// 2. Look for pointer arrays (8-byte aligned values)
// 3. Find EntityList pointer and EntityCount
// 4. Update GAMEMANAGER_ENTITYLIST and GAMEMANAGER_ENTITYCOUNT
//
// Step 3: Verify Actor Offsets
// -----------------------------
// 1. Read an entity pointer from the list
// 2. Dump that entity's memory
// 3. Find Vector3 position (usually 3 floats: X, Y, Z)
// 4. Verify other offsets (bitfield, ID, etc.)
//
// ================================================================

