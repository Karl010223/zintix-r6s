# Rainbow Six Siege - DMA External

A high-performance, read-only external cheat for Rainbow Six Siege using hardware DMA (Direct Memory Access) via MemProcFS.

## ⚡ Features

- **Hardware DMA Access** - Uses FPGA/DMA card for physical memory reading
- **Scatter Read Optimization** - Batch memory reads for 10x performance improvement
- **Read-Only Mode** - No memory writes for maximum safety
- **Dynamic Decryption** - XOR + ROL/ROR support for encrypted GameManager
- **Entity Detection** - Real-time player tracking and ESP
- **ImGui Overlay** - Clean rendering interface

## 🎯 Performance

- **~5-8ms per frame** with scatter reads (vs 60-120ms with individual reads)
- **120-200 FPS** effective performance
- **2-4 DMA transactions** per frame total

## 📋 Requirements

### Hardware
- DMA card (FPGA-based, e.g., Screamer PCIe)
- Custom firmware (impersonate WiFi/NIC device)
- FTDI drivers installed

### Software
- Windows 10/11
- Visual Studio 2019/2022
- MemProcFS library (vmm.dll, leechcore.dll)
- Rainbow Six Siege (for testing with BattlEye disabled)

## 🚀 Quick Start

### 1. Setup DMA Libraries

Copy these files to your exe output folder:
- `vmm.dll`
- `leechcore.dll`
- `FTD3XX.dll`

These are included in `rainbow-external/dependencies/dmalib/`

### 2. Find Offsets

**Launch R6S with BattlEye disabled:**
```
RainbowSix.exe /belaunch -be
```

**Use DMA Cheat Engine to find:**
1. GameManager offset
2. XOR decryption key
3. Rotation value
4. EntityList offsets

**Update in:** `rainbow-external/game/offsets.hpp`

See `DMA_SETUP_GUIDE.md` for detailed instructions.

### 3. Compile

- Open `rainbow-external.sln` in Visual Studio
- Set configuration to **Release x64**
- Build solution
- Run with R6S active

## 📁 Project Structure

```
rainbow-external/
├── core.cpp                    # Main entry point
├── dependencies/
│   ├── dmalib/                 # MemProcFS libraries
│   │   ├── vmmdll.h
│   │   ├── vmm.dll
│   │   └── leechcore.dll
│   ├── memory/                 # DMA memory handler
│   │   ├── memory.hpp
│   │   └── memory.cpp
│   ├── imgui/                  # ImGui rendering
│   ├── math/                   # Math utilities
│   └── overlay/                # Overlay system
├── game/
│   ├── offsets.hpp             # ⚠️ UPDATE THIS!
│   ├── cache/                  # Entity caching system
│   │   ├── cache.hpp
│   │   └── cache.cpp
│   └── classes/                # Actor/Camera classes
│       ├── classes.hpp
│       └── classes.cpp
└── Documentation/
    ├── DMA_SETUP_GUIDE.md      # Complete setup guide
    ├── QUICK_START.txt         # Quick reference
    └── PROJECT_CHECKLIST.md    # Action items
```

## ⚙️ How It Works

### DMA Memory Access
Uses MemProcFS to read game memory via FPGA DMA card:
```cpp
// Initialize DMA
driver.initialize();
driver.attach_to_process("RainbowSix.exe");
driver.get_module_base();

// Scatter read (batch operation)
auto scatter = driver.create_scatter_handle();
VMMDLL_Scatter_PrepareEx(scatter, address, size, buffer, nullptr);
driver.execute_scatter_read(scatter);
```

### GameManager Decryption
R6S encrypts the GameManager pointer:
```cpp
// Encrypted pointer read from static offset
uint64_t encrypted = driver.read<uint64_t>(base + GAMEMANAGER_OFFSET);

// Decrypt: ROL(encrypted XOR key, rotation)
uint64_t decrypted = _rotl64(encrypted ^ XOR_KEY, ROTATION);
```

### Entity Enumeration
Direct reading without code cave patches:
```cpp
// Layer 1: Read EntityList info
entitylist_ptr = read(gamemanager + ENTITYLIST_OFFSET);
entity_count = read(gamemanager + ENTITYCOUNT_OFFSET);

// Layer 2: Batch read all entity pointers (1 scatter transaction)
for (int i = 0; i < entity_count; i++) {
    scatter_prepare(entitylist_ptr + (i * 8));
}
scatter_execute();

// Layer 3: Read entity data as needed
```

## 🔒 Safety Features

- ✅ **Read-Only** - No memory writes
- ✅ **No Injection** - No DLL injection
- ✅ **No Patches** - No code cave modifications
- ✅ **Hardware Level** - Physical memory access

### Detection Vectors
1. **Overlay** - ImGui window (consider web radar alternative)
2. **DMA Patterns** - Memory access patterns (optimized with scatter)
3. **Firmware** - DMA card signature (use custom firmware)

## 📖 Documentation

- **DMA_SETUP_GUIDE.md** - Complete setup and offset finding guide
- **QUICK_START.txt** - Fast reference card
- **PROJECT_CHECKLIST.md** - Action items and troubleshooting
- **CONVERSION_SUMMARY.md** - Technical details of the conversion

## ⚠️ Important Notes

### Offset Updates Required
All offsets in `game/offsets.hpp` are **PLACEHOLDERS**. You must:
1. Use DMA Cheat Engine to find current values
2. Update the configuration file
3. Recompile the project

### Legal Disclaimer
This project is for **educational purposes only**. Using cheats in online games violates terms of service and may result in bans. Test only in offline mode with BattlEye disabled.

### Recommended Testing Setup
- Offline Custom Game
- BattlEye disabled (`/belaunch -be`)
- Second PC for DMA card

## 🛠️ Troubleshooting

### "DMA initialization failed"
- Check vmm.dll/leechcore.dll in exe folder
- Verify DMA card drivers installed
- Check FPGA firmware loaded

### "Invalid GameManager address"
- Update XOR key in offsets.hpp
- Update rotation value
- Try both ROL and ROR decryption

### "No entities showing"
- Update EntityList offsets
- Verify GameManager decryption works
- Check console for errors

## 🎓 Credits

- **MemProcFS** - https://github.com/ufrisk/MemProcFS
- **ImGui** - https://github.com/ocornut/imgui
- Original architecture by project contributors

## 📜 License

This project is provided as-is for educational purposes.

---

**⚠️ Use responsibly and only for learning purposes!**

For detailed setup instructions, see `DMA_SETUP_GUIDE.md`

