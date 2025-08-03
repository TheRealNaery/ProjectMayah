# Project Mayah - AI Assistant Context

## Project Overview
Project Mayah is a Malaysian folklore horror co-op game built in Unreal Engine 5.4. The game features 1-4 player cooperative gameplay set in the haunted Sekolah Pandak Mayah (Malaysian secondary school), where players encounter traditional Malaysian supernatural entities across 6 interconnected episodes.

## Key Project Values
- **Cultural Authenticity**: Respectful representation of Malaysian folklore with guidance from cultural consultants
- **Atmospheric Horror**: Focus on tension and fear through environmental storytelling, not jump scares
- **Cooperative Gameplay**: All mechanics designed for teamwork and communication
- **Educational Elements**: Integrate Malaysian culture and mythology learning

## Technical Stack
- **Engine**: Unreal Engine 5.4 with Lumen lighting and World Partition
- **Primary Language**: C++ following Epic Games coding standards
- **Networking**: UE5 replication system for 4-player co-op
- **Platform**: PC (Steam) initial release, potential console ports
- **Build System**: BuildGraph automation with JSON configuration

## Code Conventions
### C++ Standards
- Follow Epic Games C++ Coding Standards
- Use `UCLASS()`, `UPROPERTY()`, `UFUNCTION()` macros appropriately
- Prefix: `A` for Actors, `U` for UObjects, `F` for structs, `E` for enums
- Always use `Super::` for parent class calls

### Blueprint Naming
- `BP_` prefix for Blueprints (e.g., `BP_Pontianak`)
- `BPI_` prefix for Blueprint Interfaces
- `M_` for Materials, `T_` for Textures
- `SM_` for Static Meshes, `SK_` for Skeletal Meshes

### Folder Structure
```
Content/
├── Core/           # Core gameplay systems
├── Creatures/      # Supernatural entities
├── Environment/    # Level assets and materials
├── UI/            # User interface elements
└── Audio/         # Sound effects and music
```

## Common Pitfalls to Avoid
1. **Network Replication**: Always consider multiplayer when implementing features
2. **Performance**: Horror atmosphere requires careful optimization of lighting/fog
3. **Cultural Sensitivity**: Verify folklore representations with documentation
4. **Save System**: Account for co-op progression and host migration

## AI Assistant Guidelines
- Prioritize multiplayer-safe implementations
- Reference cultural documentation before implementing folklore elements
- Optimize for atmospheric rendering (fog, lighting, shadows)
- Include error handling for network disconnections
- Comment code with cultural context where relevant

## Quick Commands
- Build: `Engine/Build/BatchFiles/Build.bat MayahEditor Win64 Development`
- Run Tests: `Engine/Binaries/Win64/UnrealEditor.exe MayahEditor -ExecCmds="Automation RunTests Project.Mayah"`
- Package: Use BuildGraph script at `/Build/Scripts/PackageMayah.xml`

## Current Development Focus
Implementing Episode 1 (The Pontianak's Cry) with core mechanics:
- Salt barrier system for temporary safe zones
- Holy water mechanics for spirit banishment
- Cooperative ritual completion system
- Pontianak AI behavior with cultural accuracy

## Documentation Links
- Full GDD: `/Documentation/GDD/MayahGDD_v1.pdf`
- Cultural Research: `/Documentation/Culture/MalaysianFolklore.md`
- Technical Specs: `/Documentation/Technical/UE5_Architecture.md`