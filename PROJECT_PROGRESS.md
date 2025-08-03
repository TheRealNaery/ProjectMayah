# Project Mayah - Development Progress & Version Tracking

## Project Overview
**Project Mayah** is a Malaysian folklore horror co-op game built in Unreal Engine 5.4, featuring 1-4 player cooperative gameplay set in the haunted Sekolah Pandak Mayah (Malaysian secondary school). Players encounter traditional Malaysian supernatural entities across 6 interconnected episodes.

---

## Current Status: **ALPHA v0.2.0** 
**Status**: ✅ **Buildable & Playable** | **Date**: August 3, 2025

### Quick Start
1. **Launch**: Open `ProjectMayah.uproject` in UE 5.4
2. **Play**: Hit Play button in editor (map loads to Minimal_Default)
3. **Lighting Fix**: If too dark, open console (~) and run: `r.Exposure.Bias 5.0`

---

## Version History

### v0.2.0 - August 3, 2025 | Lighting & Compilation Fixes
**Major Fixes Applied:**
- ✅ **Compilation Errors Resolved**
  - Fixed missing `HeadMountedDisplayFunctionLibrary.h` (deprecated in UE 5.4)
  - Fixed `TakeDamage` function signature to properly override `APawn`
  - Added `TakeDamageSimple` for Blueprint compatibility
  - Updated `PontianakCreature` to use new function signature

- ✅ **Black Screen/Lighting Issues Fixed**
  - Updated default maps from missing `FirstPersonMap` to existing `Minimal_Default`
  - Disabled auto exposure for consistent lighting
  - Set exposure bias to 5.0 for better visibility
  - Added Lumen global illumination improvements
  - Created automatic lighting fixes in `MayahGameMode::ApplyLightingFixes()`

- ✅ **Configuration & Utilities Added**
  - `Config/ConsoleVariables.ini` - Automatic lighting settings
  - `fix_lighting.bat` - Manual lighting fix utility
  - Updated `DefaultEngine.ini` with proper lighting settings

**Commit**: `4e9f941` - "Fix: Resolve compilation errors and lighting issues"

### v0.1.0 - Initial Commit
**Base Features:**
- Core C++ classes implemented
- Malaysian horror game framework
- Multiplayer co-op architecture (1-4 players)
- Episode system foundation
- Character classes: `AMayahPlayerCharacter`, `APontianakCreature`
- Game systems: Fear mechanics, health, flashlight battery
- Networking: Steam integration, replication setup

**Commit**: `9512c7f` - "Initial commit: Project Mayah Malaysian folklore horror co-op game"

---

## Core Systems Status

### ✅ **Completed & Working**
| System | Status | Description |
|--------|---------|-------------|
| **Project Setup** | ✅ Complete | UE 5.4, C++, Steam integration |
| **Compilation** | ✅ Fixed | All build errors resolved |
| **Basic Lighting** | ✅ Fixed | Visibility issues resolved |
| **Character System** | ✅ Functional | Player movement, camera, input |
| **Fear Mechanics** | ✅ Implemented | Personal fear levels, decay system |
| **Health System** | ✅ Implemented | Damage, healing, death states |
| **Multiplayer Base** | ✅ Implemented | 4-player co-op, replication |
| **Game Mode** | ✅ Functional | Episode management, player tracking |

### 🔄 **In Progress**
| System | Status | Next Steps |
|--------|---------|------------|
| **Level Design** | 🔄 Using Placeholder | Create Sekolah Pandak Mayah level |
| **Pontianak AI** | 🔄 Basic Structure | Implement behavior trees, state machine |
| **Horror Atmosphere** | 🔄 Framework | Sound design, visual effects |
| **Interaction System** | 🔄 Placeholder | Salt barriers, holy water, rituals |

### ❌ **Not Started**
- Custom levels/maps for Malaysian school setting
- Audio implementation (Malaysian folklore sounds)
- Advanced lighting for horror atmosphere
- Save/load system
- UI/UX design
- Cultural content integration
- Episode-specific mechanics
- Advanced networking features

---

## Technical Architecture

### **Core Classes**
```cpp
AMayahGameMode          // Episode management, multiplayer coordination
AMayahPlayerCharacter   // Player mechanics, fear system, health
APontianakCreature      // Primary antagonist AI and behavior
AHorrorAtmosphereController // Environmental horror effects
```

### **Key Systems**
- **Engine**: Unreal Engine 5.4
- **Language**: C++ (Epic Games coding standards)
- **Networking**: UE5 replication + Steam integration
- **Rendering**: Lumen global illumination, Nanite virtualized geometry
- **Platform**: PC (Steam) - Console ports planned

### **File Structure**
```
ProjectMayah/
├── Source/ProjectMayah/           # Core C++ code
│   ├── Public/                    # Header files
│   └── Private/                   # Implementation files
├── Content/                       # Game assets
│   ├── StarterContent/           # Base UE content (temporary)
│   ├── Core/                     # Core gameplay systems
│   ├── Creatures/                # Supernatural entities
│   ├── Environment/              # Level assets
│   ├── UI/                       # User interface
│   └── Audio/                    # Sound effects
├── Config/                       # Project configuration
└── Documentation/                # Design docs, cultural research
```

---

## Known Issues & Limitations

### **Current Issues**
- 🔧 **Live Coding Conflicts**: Build fails when editor is running with Live Coding active
  - **Workaround**: Close editor before building or use Ctrl+Alt+F11
- 🎨 **Placeholder Content**: Using StarterContent instead of custom Malaysian assets
- 🌙 **Lighting Tuning**: May need adjustment for different horror scenarios

### **Technical Debt**
- Need custom Malaysian school environment
- Placeholder interaction system needs full implementation
- Audio system not yet integrated
- Cultural authenticity review pending

---

## Development Workflow

### **Building & Running**
```bash
# Build the project
"C:\Program Files\Epic Games\UE_5.4\Engine\Binaries\DotNET\UnrealBuildTool\UnrealBuildTool.exe" ProjectMayahEditor Win64 Development -project="C:\WorkSpace\MayahV2\ProjectMayah.uproject"

# Quick lighting fix (if needed)
# In UE console: r.Exposure.Bias 5.0

# Git workflow
git add .
git commit -m "Description of changes"
```

### **Testing Checklist**
- [ ] Project builds without errors
- [ ] Editor launches and loads Minimal_Default map
- [ ] PIE (Play in Editor) starts without black screen
- [ ] Player character spawns and can move
- [ ] Fear and health systems functional
- [ ] Multiplayer connections work (local testing)

---

## Cultural Authenticity Notes

### **Malaysian Folklore Elements**
- **Pontianak**: Vampiric spirit, primary antagonist
- **Setting**: Malaysian secondary school (Sekolah Pandak Mayah)
- **Protective Items**: Salt barriers, holy water, prayers
- **Cultural Respect**: Guidance from cultural consultants planned

### **Research Documentation**
- Location: `/Documentation/Culture/MalaysianFolklore.md` (planned)
- Consultant reviews required before release
- Authentic sound design and visual representation needed

---

## Next Development Priorities

### **Immediate (Sprint 1)**
1. **Custom Level Creation**
   - Design Sekolah Pandak Mayah layout
   - Implement proper horror lighting
   - Add Malaysian architectural elements

2. **Pontianak AI Enhancement**
   - Behavior tree implementation
   - State machine for hunting/stalking/retreat
   - Sound integration

3. **Interaction System**
   - Salt barrier mechanics
   - Holy water effects
   - Ritual completion system

### **Medium Term (Sprint 2-3)**
- Audio system integration
- Custom UI design
- Save/load system
- Episode 1 full implementation

### **Long Term (Release Preparation)**
- Cultural authenticity review
- Full episode content (Episodes 2-6)
- Console port preparation
- Steam store integration

---

## Performance & Optimization

### **Current Performance**
- **Build Time**: ~7-12 seconds for incremental builds
- **Editor Startup**: ~30 seconds with hot reload
- **PIE Launch**: <1 second
- **Memory Usage**: Standard UE5 requirements

### **Optimization Targets**
- Lumen lighting optimization for horror scenes
- Texture streaming for detailed Malaysian environments
- Network optimization for 4-player co-op
- Audio optimization for spatial horror effects

---

## Team & Collaboration

### **Development Team**
- **AI Assistant (Claude)**: Technical implementation, code architecture
- **Project Lead**: Game design, cultural oversight
- **Cultural Consultants**: (To be added) Malaysian folklore accuracy

### **External Resources**
- Epic Games documentation for UE5
- Malaysian cultural research materials
- Horror game design references
- Multiplayer networking best practices

---

## Contact & Support

### **Documentation**
- Technical specs: `/Documentation/Technical/UE5_Architecture.md`
- Game design: `/Documentation/GDD/MayahGDD_v1.pdf`
- Cultural research: `/Documentation/Culture/MalaysianFolklore.md`

### **Quick Commands Reference**
```bash
# Lighting fixes
r.DefaultFeature.AutoExposure 0
r.Exposure.Bias 5.0

# Build commands  
Engine/Build/BatchFiles/Build.bat MayahEditor Win64 Development

# Git shortcuts
git status
git log --oneline -10
```

---

**Last Updated**: August 3, 2025  
**Next Review**: August 10, 2025  
**Version**: v0.2.0  
**Build Status**: ✅ Stable