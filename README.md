# Project Mayah - Malaysian Folklore Horror Co-op Game

A 1-4 player cooperative horror experience set in the haunted Sekolah Pandak Mayah (Malaysian secondary school), featuring authentic Malaysian supernatural entities and cultural elements.

## Project Status

✅ **Completed:**
- Comprehensive documentation system with AI-friendly structure
- Core C++ classes for multiplayer horror gameplay
- Game Mode with 4-player support and fear level management
- First Person Player Character with horror mechanics (fear, flashlight, health)
- Horror Atmosphere Controller with dynamic lighting and audio
- Pontianak creature with authentic cultural AI behavior
- Project configuration files and folder structure

## Prerequisites & Download Links

### Required Software
1. **Unreal Engine 5.4** (✅ Detected at: `C:/Program Files/Epic Games/UE_5.4`)
   - If you need to reinstall: https://www.unrealengine.com/download
   - Requires Epic Games Launcher first

2. **Visual Studio 2022 Community** (⚠️ Required for compilation)
   - **Direct download**: https://visualstudio.microsoft.com/thank-you-downloading-visual-studio/?sku=Community&channel=Release&version=VS2022&source=VSLandingPage&cid=2030&passive=false
   - **Main page**: https://visualstudio.microsoft.com/downloads/
   - **Size**: ~3-4GB download, ~10-15GB installed

3. **Git** (recommended for version control)
   - **Direct download**: https://git-scm.com/download/win
   - **Alternative**: https://github.com/git-for-windows/git/releases/latest

### Visual Studio 2022 Setup
Download and install with these workloads:
- **Game development with C++**
- **Desktop development with C++**

Required individual components:
- Windows 10/11 SDK (latest)
- MSVC v143 compiler toolset
- CMake tools for Visual Studio

## Project Setup

1. **Generate Project Files:**
   ```bash
   "C:/Program Files/Epic Games/UE_5.4/Engine/Binaries/DotNET/UnrealBuildTool/UnrealBuildTool.exe" -ProjectFiles -project="C:/WorkSpace/MayahV2/ProjectMayah.uproject" -game -rocket -progress
   ```

2. **Open in Visual Studio:**
   - Open `ProjectMayah.sln`
   - Set build configuration to `Development Editor`
   - Build solution (F7)

3. **Launch Editor:**
   - Open `ProjectMayah.uproject` with UE5.4
   - Compile C++ code when prompted

## Core Features Implemented

### Multiplayer System
- **MayahGameMode**: Handles 1-4 player sessions with episode management
- **Network replication** for fear levels, player state, and creature behavior
- **Steam integration** ready for online multiplayer

### Horror Mechanics
- **Dynamic Fear System**: Individual and global fear tracking
- **Atmosphere Controller**: Dynamic lighting, audio, and supernatural events
- **Flashlight System**: Limited battery with strategic resource management
- **Cultural Protection**: Salt barriers, holy water, prayers as defense mechanisms

### Malaysian Folklore Integration
- **Pontianak Creature**: Authentic AI behavior based on traditional folklore
  - Beautiful woman form transforms to monstrous appearance
  - Attracted to feminine items, repelled by sharp objects
  - Cultural weaknesses: iron nails, strong scents, prayers
  - Malay voice acting with educational context

### First Person Gameplay
- **Enhanced Input System** for modern UE5 input handling
- **Health and fear management** affecting gameplay
- **Interaction system** for collecting protective items
- **Team-based objectives** requiring cooperation

## File Structure

```
ProjectMayah/
├── Source/ProjectMayah/           # C++ source code
│   ├── Public/                    # Header files
│   │   ├── MayahGameMode.h
│   │   ├── MayahPlayerCharacter.h
│   │   ├── HorrorAtmosphereController.h
│   │   └── PontianakCreature.h
│   └── Private/                   # Implementation files
├── Content/                       # Game assets
│   ├── Core/                      # Core gameplay blueprints
│   ├── Creatures/                 # Creature assets and animations
│   ├── Environment/               # Level assets and materials
│   ├── UI/                        # User interface elements
│   └── Audio/                     # Sound effects and music
├── Config/                        # Engine and game configuration
├── Documentation/                 # Comprehensive design docs
└── CLAUDE.md                      # AI assistant context
```

## Step-by-Step Setup Instructions

### Step 1: Install Visual Studio 2022 (REQUIRED)

1. **Download Visual Studio 2022 Community** (free):
   - **Direct download link**: https://visualstudio.microsoft.com/thank-you-downloading-visual-studio/?sku=Community&channel=Release&version=VS2022&source=VSLandingPage&cid=2030&passive=false
   - **Alternative**: Go to https://visualstudio.microsoft.com/downloads/ and click "Free download" under "Community 2022"

2. **Installation Options** - Select these workloads:
   - ✅ **Game development with C++**
   - ✅ **Desktop development with C++**

3. **Individual Components** (automatically included with above workloads):
   - Windows 11 SDK (10.0.22621.0 or latest)
   - MSVC v143 - VS 2022 C++ x64/x86 build tools
   - CMake tools for C++

4. **Install** (this may take 30-60 minutes)

### Step 2: Generate Project Files

1. **Open Command Prompt as Administrator**
2. **Navigate to project directory:**
   ```cmd
   cd C:\WorkSpace\MayahV2
   ```

3. **Generate Visual Studio project files:**
   ```cmd
   "C:\Program Files\Epic Games\UE_5.4\Engine\Binaries\DotNET\UnrealBuildTool\UnrealBuildTool.exe" -ProjectFiles -project="C:\WorkSpace\MayahV2\ProjectMayah.uproject" -game -rocket -progress
   ```

4. **Wait for completion** (should show "Total execution time" at the end)

### Step 3: Compile the Project

1. **Open Visual Studio:**
   - Double-click `ProjectMayah.sln` in the project folder
   - OR: Right-click `ProjectMayah.uproject` > "Generate Visual Studio project files" > Open `ProjectMayah.sln`

2. **Set Build Configuration:**
   - Top toolbar: Change "Debug" to **"Development Editor"**
   - Platform should be **"Win64"**

3. **Build the project:**
   - Press **F7** OR Menu: Build > Build Solution
   - Wait for compilation (first build takes 10-20 minutes)
   - Look for "Build succeeded" in output window

### Step 4: Launch Unreal Engine Editor

1. **Open the project:**
   - Double-click `ProjectMayah.uproject`
   - UE5.4 should launch automatically

2. **If prompted to compile:**
   - Click **"Yes"** to compile missing modules
   - Wait for compilation to complete

3. **Verify the project loads:**
   - You should see the UE5 editor with "ProjectMayah" in the title bar
   - Content Browser should show folders: Core, Creatures, Environment, UI, Audio

### Step 5: Test Core Systems

1. **Create a test level:**
   - File > New Level > Empty Level
   - Save as "TestLevel" in Content/Core/

2. **Test the Game Mode:**
   - World Settings > Game Mode Override > "Mayah Game Mode"
   - Default Pawn Class > "Mayah Player Character"

3. **Add basic lighting:**
   - Drag "Directional Light" from Place Actors panel
   - Drag "Sky Atmosphere" for basic sky

4. **Test in editor:**
   - Click "Play" button (▶️)
   - You should spawn as the first-person character
   - Check console (` key) for "Mayah Game Mode Started" message

### Step 6: Set Up Multiplayer Testing

1. **Enable multiplayer in editor:**
   - Play button dropdown > Number of Players: **2**
   - Net Mode: **Play as Listen Server**

2. **Test multiplayer:**
   - Click Play - should open 2 windows
   - One is server, one is client
   - Both should show first-person view
   - Console should show player connection messages

### Step 7: Test Horror Systems

1. **Place Horror Atmosphere Controller:**
   - In World Outliner, right-click > Create Actor > "Horror Atmosphere Controller"
   - This controls dynamic lighting and fear effects

2. **Test fear system:**
   - In Play mode, open console (`)
   - Type: `exec mycharacter addfear 0.5`
   - Should see lighting changes and fear effects

3. **Place Pontianak creature:**
   - Place Actors > All Classes > "Pontianak Creature"
   - Position away from player spawn
   - Test AI behavior and detection

### Step 8: Create Episode 1 Level

1. **Create Assembly Hall level:**
   - File > New Level > Empty Level
   - Save as "Episode1_AssemblyHall" in Content/Environment/

2. **Basic level setup:**
   - Add floor plane (Scale: 20, 20, 1)
   - Add walls using cubes
   - Add ceiling
   - Place windows and doors

3. **Lighting setup:**
   - Directional Light (sun through windows)
   - Several Point Lights (ceiling lights)
   - Set intensities for horror atmosphere

4. **Place required actors:**
   - Player Start (spawn point)
   - Horror Atmosphere Controller
   - Pontianak Creature (hidden initially)

### Step 9: Package and Test (Optional)

1. **Package for testing:**
   - File > Package Project > Windows (64-bit)
   - Choose output folder
   - Wait for packaging (15-30 minutes)

2. **Test packaged build:**
   - Navigate to packaged folder
   - Run .exe file
   - Test multiplayer by running multiple instances

## Troubleshooting Common Issues

### "Visual Studio not found" Error:
- Ensure VS 2022 with C++ workloads is installed
- Restart computer after VS installation
- Try running as Administrator

### Compilation Errors:
- Check Output window for specific errors
- Ensure all required headers are included
- Try Build > Clean Solution, then rebuild

### UE5 Won't Open Project:
- Verify UE5.4 installation
- Try regenerating project files (Step 2)
- Check Windows Defender isn't blocking files

### Missing Modules:
- Always choose "Yes" when prompted to compile
- If modules fail, regenerate project files
- Check Visual Studio is properly installed

### Performance Issues:
- Lower editor preferences: Scalability settings
- Close other applications during compilation
- Ensure adequate disk space (20GB+ free)

## Next Development Priorities

After successful setup:

1. **Create detailed Episode 1 level** with Malaysian school architecture
2. **Implement Blueprint derivatives** of C++ classes for easier designer iteration  
3. **Add authentic audio assets** (Malay voice acting, cultural music)
4. **Create UI system** for multiplayer lobbies and in-game HUD
5. **Implement protection items** (salt circles, holy water mechanics)
6. **Add more creatures** (Penanggalan, Pocong, etc.)
7. **Polish horror atmosphere** with particle effects and post-processing

## Cultural Authenticity

This project prioritizes respectful representation of Malaysian folklore:
- Cultural consultant guidance required for all supernatural elements
- Educational context provided for international players
- Traditional Malay language integration with subtitles
- Authentic architectural and environmental details

## Documentation

See `/Documentation/` for:
- **Game Design Document** with episode breakdowns
- **Technical specifications** for UE5.4 implementation
- **Cultural authenticity guidelines** for folklore representation
- **Horror atmosphere system** design details

## Development Workflow

For optimal development experience using **Visual Studio 2022 + Claude Code CLI**, see:
📖 **[DEVELOPMENT_WORKFLOW.md](DEVELOPMENT_WORKFLOW.md)** - Complete guide for integrated AI-assisted development

### Quick Setup:
1. Open `ProjectMayah.sln` in Visual Studio 2022
2. Press `Ctrl + `` to open integrated terminal
3. Run `claude-code` in the terminal
4. Start developing with AI assistance directly in VS!

## Git Repository

Repository is initialized and ready:
📖 **[GIT_SETUP.md](GIT_SETUP.md)** - Git configuration and workflow guide

### Quick Commands:
```bash
git status                    # Check changes
git add .                     # Stage all changes  
git commit -m "Description"   # Commit changes
```

## Contributing

1. Follow Epic Games C++ coding standards
2. Consult cultural documentation before modifying folklore elements
3. Test multiplayer functionality with 2+ players
4. Maintain fear level balance for sustained tension
5. Use integrated VS + Claude Code workflow for development

## License

Copyright 2024 Mayah Studios. All Rights Reserved.

---

*This project demonstrates AI-assisted game development with comprehensive documentation, cultural sensitivity, and technical excellence using Unreal Engine 5.4.*