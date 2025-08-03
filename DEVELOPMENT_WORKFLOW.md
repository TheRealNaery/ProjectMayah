# Development Workflow Guide - Visual Studio + Claude Code CLI

**The Perfect Hybrid Setup for Project Mayah Development**

## 🎯 **Overview**

This guide shows how to use **Visual Studio 2022** with **Claude Code CLI** integrated in the same window for seamless UE5 C++ development. You get professional IDE power with AI architecture assistance.

## 🖥️ **Visual Studio + Claude Code Integration**

### **Setup Steps:**

1. **Install Visual Studio 2022** (see main README.md)
2. **Open your project:**
   ```bash
   # Double-click or open from VS:
   C:\WorkSpace\MayahV2\ProjectMayah.sln
   ```

3. **Open integrated terminal in Visual Studio:**
   - **Menu**: `View` → `Terminal`
   - **Shortcut**: `Ctrl + `` (backtick key)
   - **Alternative**: Right-click in Solution Explorer → "Open in Terminal"

4. **Launch Claude Code CLI in VS terminal:**
   ```bash
   C:\WorkSpace\MayahV2> claude-code
   # Now you can chat with Claude while VS is open!
   ```

## 🚀 **Optimal Window Layout**

### **Recommended Split Screen:**
```
┌─────────────────────────────────────────────────────────┐
│  Visual Studio 2022 - Project Mayah                    │
│  ┌─────────────────────────────────────────────────────┐ │
│  │  C++ Code Editor (60% height)                      │ │
│  │  ├─ MayahPlayerCharacter.h                         │ │
│  │  ├─ PontianakCreature.cpp                         │ │
│  │  ├─ HorrorAtmosphereController.h                  │ │
│  │  │  - Real-time IntelliSense                       │ │
│  │  │  - Error highlighting                           │ │
│  │  │  - Instant file refresh when Claude changes     │ │
│  └─────────────────────────────────────────────────────┘ │
│  ┌─────────────────────────────────────────────────────┐ │
│  │  Integrated Terminal (40% height)                  │ │
│  │  ┌─ Claude Code CLI ───────────────────────────────┐ │ │
│  │  │ > "Add sprint mechanic to player character"     │ │ │
│  │  │ > "Create new creature: Penanggalan"           │ │ │
│  │  │ > "Fix multiplayer synchronization bug"        │ │ │
│  │  │ > "Add Malaysian cultural audio cues"          │ │ │
│  │  └─────────────────────────────────────────────────┘ │ │
│  └─────────────────────────────────────────────────────┘ │
└─────────────────────────────────────────────────────────┘
```

### **Configure Terminal Layout:**
1. **Dock terminal at bottom** for horizontal split
2. **Resize panels** - drag the separator to preferred ratio
3. **Multiple terminal tabs** available:
   - Tab 1: Claude Code CLI
   - Tab 2: Git commands
   - Tab 3: Build commands

## ⚡ **Perfect Development Workflow**

### **Typical Development Session:**

```bash
# 1. Start Visual Studio with project
ProjectMayah.sln opens

# 2. Open integrated terminal (Ctrl + `)
VS Terminal> claude-code

# 3. Begin AI-assisted development
Claude> "Add a stamina system for player sprinting"
[Claude generates/modifies C++ files]

# 4. Compile immediately in VS
Press F7 (Build Solution)
[IntelliSense updates with new code]

# 5. Test in UE5 Editor
Press F5 (Debug) or launch UE5 separately

# 6. Iterate based on results
Claude> "The stamina drains too fast, slow it down"
[Claude adjusts values]

# 7. Quick recompile
Press F7 again

# 8. Continue development cycle
Claude> "Now add stamina UI widget"
```

### **Real Example - Adding New Feature:**

```bash
# VS Terminal:
You: "Create a new protection item system - holy water bottles"

Claude: I'll create a holy water protection system:
1. UHolyWaterItem class for the item
2. Interaction with Pontianak creature
3. Inventory integration with player
4. Multiplayer replication
[Files created/modified automatically]

# VS Editor:
- New files appear in Solution Explorer
- IntelliSense immediately recognizes new classes
- Error highlighting shows any issues

# Immediate Actions:
Press F7 → Build Solution
Check Output window for any compile errors
Press F5 → Debug in UE5 Editor

# Continue iteration:
You: "The holy water range is too small, increase it"

Claude: [Adjusts HolyWaterRange constant in code]

Press F7 → Recompile
Test immediately
```

## 🔧 **Terminal Configuration**

### **Setup Default Terminal:**
1. `Tools` → `Options`
2. `Terminal` → `General`
3. **Default Shell**: Command Prompt or PowerShell
4. **Startup Location**: Project folder
5. **Font**: Consolas or Fira Code for better readability

### **Useful Terminal Aliases:**
```bash
# Add to your terminal profile:
doskey cc=claude-code
doskey build="C:\Program Files\Epic Games\UE_5.4\Engine\Binaries\DotNET\UnrealBuildTool\UnrealBuildTool.exe" ProjectMayah Win64 Development
doskey ue5="C:\Program Files\Epic Games\UE_5.4\Engine\Binaries\Win64\UnrealEditor.exe" "C:\WorkSpace\MayahV2\ProjectMayah.uproject"
doskey gs=git status
doskey gc=git commit -m
doskey gp=git push
```

## 🎮 **Development Patterns**

### **Feature Development Cycle:**

1. **Planning Phase:**
   ```bash
   You: "I want to add Episode 2 with Penanggalan creature"
   Claude: [Creates comprehensive plan and file structure]
   ```

2. **Implementation Phase:**
   ```bash
   Claude: [Generates C++ classes, configs, documentation]
   VS Editor: [Shows new files with full IntelliSense]
   ```

3. **Compilation Phase:**
   ```bash
   Press F7 in VS
   Check for errors in Output window
   Fix any issues with Claude's help
   ```

4. **Testing Phase:**
   ```bash
   Press F5 to debug
   Or launch UE5 Editor separately
   Test multiplayer functionality
   ```

5. **Iteration Phase:**
   ```bash
   You: "Penanggalan moves too fast"
   Claude: [Adjusts speed values]
   Press F7 → Quick recompile → Test
   ```

### **Debugging Workflow:**

```bash
# When you encounter issues:
You: "Getting compile error on line 47 of PontianakCreature.cpp"

Claude: Let me examine the error:
1. [Reads the file and identifies issue]
2. [Explains the problem]
3. [Provides fixed code]

# In VS:
- Set breakpoints on Claude's suggested lines
- Press F5 to debug
- Step through code execution
- Report findings back to Claude
```

### **Multiplayer Testing:**

```bash
# VS Terminal:
You: "Set up multiplayer testing for 2 players"

Claude: [Configures launch parameters and networking]

# VS Debugging:
- Launch with multiplayer configuration
- Debug server and client simultaneously
- Use VS's multiple process debugging
```

## 🚫 **What This ISN'T vs What It IS**

### **This is NOT:**
- ❌ Auto-completion inside VS editor (like Copilot)
- ❌ Pop-up suggestions while typing
- ❌ Real-time code analysis in editor
- ❌ Built-in VS extension

### **This IS:**
- ✅ **Architectural AI partner** for system design
- ✅ **Full project development** assistant
- ✅ **File creation and modification** at scale
- ✅ **Documentation integration** with code
- ✅ **Multiplayer-aware** development
- ✅ **Cultural authenticity** guidance for folklore elements

## 🔄 **Git Integration Workflow**

### **Version Control with AI Development:**

```bash
# Terminal Tab 1: Claude Code CLI
You: "Add new Malaysian protective charm system"
Claude: [Creates multiple files and systems]

# Terminal Tab 2: Git commands
git status
git add .
git commit -m "Add protective charm system with Malaysian cultural elements

- Created UProtectiveCharm base class
- Implemented salt circle mechanics  
- Added prayer-based protection
- Integrated with horror atmosphere system

🤖 Generated with Claude Code"

git push
```

## 📊 **Performance Tips**

### **Optimize VS + Claude Code:**

1. **Close unnecessary VS features:**
   - Disable Live Unit Testing
   - Reduce IntelliSense database scanning
   - Close unused document tabs

2. **Terminal performance:**
   - Use Command Prompt for fastest response
   - Limit terminal history buffer
   - Close unused terminal tabs

3. **Memory management:**
   - Close UE5 Editor when doing heavy coding
   - Restart VS after major Claude changes
   - Use Task Manager to monitor RAM usage

## 🎯 **Advantages of This Setup**

### **Compared to Separate Tools:**

| Workflow | VS + Claude CLI | Separate Windows |
|----------|----------------|------------------|
| **Context Switching** | None | Constant |
| **File Refresh** | Instant | Manual |
| **Compilation** | Immediate | Delayed |
| **Debugging** | Integrated | Complex |
| **Screen Space** | Efficient | Cluttered |

### **Compared to AI Extensions:**

| Feature | VS Extensions | Claude CLI Integration |
|---------|---------------|----------------------|
| **Scope** | Single file | Entire project |
| **Architecture** | Code completion | System design |
| **Learning** | Limited context | Full project understanding |
| **Cultural Elements** | Generic | Malaysian folklore specific |
| **Documentation** | None | Comprehensive |

## 🎉 **Quick Start Checklist**

### **Daily Development Setup:**
- [ ] Open Visual Studio 2022
- [ ] Load ProjectMayah.sln
- [ ] Open terminal (`Ctrl + ` `)
- [ ] Launch Claude Code CLI
- [ ] Start development session

### **Before Major Changes:**
- [ ] Create git branch: `git checkout -b feature/new-system`
- [ ] Plan with Claude: "Design X system for Malaysian folklore game"
- [ ] Review cultural authenticity requirements
- [ ] Implement with VS + Claude workflow
- [ ] Test multiplayer functionality
- [ ] Merge when complete

## 📞 **Getting Help**

### **When Things Go Wrong:**

1. **Compilation errors**: Ask Claude to analyze the specific error message
2. **VS performance issues**: Restart VS, check Task Manager
3. **Claude connectivity**: Check internet connection, restart CLI
4. **Git conflicts**: Use VS's built-in Git tools + Claude guidance
5. **UE5 integration**: Check project settings, regenerate project files

### **Best Practices:**
- **Save frequently** in VS (Ctrl+S)
- **Commit often** to git
- **Test multiplayer** after major changes
- **Verify cultural elements** with documentation
- **Keep terminal history** for reference

---

**This workflow gives you the power of a professional C++ IDE combined with AI architecture assistance, specifically tuned for Malaysian folklore horror game development!** 🎮🇲🇾