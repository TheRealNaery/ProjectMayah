---
title: "Unreal Engine 5.4 Technical Specifications"
category: "technical_design"
tags: ["ue5", "technical_specs", "engine_configuration", "performance", "multiplayer"]
implementation_status: "in_development"
dependencies: ["multiplayer_system", "rendering_pipeline", "build_automation"]
performance_impact: "critical"
multiplayer_considerations: true
author: "Technical Team"
---

# Unreal Engine 5.4 Technical Specifications

## Engine Configuration

### Core Settings
```ini
[/Script/Engine.Engine]
GameEngine=/Script/Engine.GameEngine
GameViewportClientClassName=/Script/Engine.GameViewportClient
LocalPlayerClassName=/Script/Engine.LocalPlayer
WorldSettingsClassName=/Script/Engine.WorldSettings
NavigationSystemClassName=/Script/NavigationSystem.NavigationSystemV1
AvoidanceManagerClassName=/Script/Engine.AvoidanceManager
PhysicsCollisionHandlerClassName=/Script/Engine.PhysicsCollisionHandler
GameUserSettingsClassName=/Script/Engine.GameUserSettings
AIControllerClassName=/Script/AIModule.AIController

[/Script/Engine.RendererSettings]
r.DefaultFeature.AutoExposure=True
r.DefaultFeature.AutoExposure.Method=2
r.DefaultFeature.AutoExposure.Bias=0.5
r.DefaultFeature.LocalExposure.HighlightContrastScale=0.8
r.DefaultFeature.LocalExposure.ShadowContrastScale=0.8
r.GenerateMeshDistanceFields=True
r.DynamicGlobalIlluminationMethod=1
r.ReflectionMethod=1
r.Shadow.Virtual.Enable=1
r.DefaultFeature.MotionBlur=True
r.DefaultFeature.LensFlare=True
r.TemporalAA.Upsampling=True
r.AntiAliasingMethod=3
r.MSAACount=2
r.DefaultFeature.LightUnits=1
r.DefaultBackBufferPixelFormat=4
r.AllowGlobalClipPlane=False
r.GBufferFormat=1
r.MorphTarget.Mode=True
r.GPUCrashDebugging=False
```

### Project Structure
```
MayahProject/
├── Source/
│   ├── Mayah/
│   │   ├── Private/
│   │   │   ├── AI/
│   │   │   ├── Characters/
│   │   │   ├── Gameplay/
│   │   │   ├── Multiplayer/
│   │   │   └── Horror/
│   │   └── Public/
│   │       ├── AI/
│   │       ├── Characters/
│   │       ├── Gameplay/
│   │       ├── Multiplayer/
│   │       └── Horror/
│   └── Mayah.Target.cs
├── Content/
│   ├── Core/
│   ├── Creatures/
│   ├── Environment/
│   ├── UI/
│   └── Audio/
├── Config/
└── Build/
```

## Multiplayer Architecture

### Network Configuration
```cpp
// MayahGameMode.h
UCLASS()
class MAYAH_API AMayahGameMode : public AGameModeBase
{
    GENERATED_BODY()
    
public:
    AMayahGameMode();
    
    // Player management
    virtual void PostLogin(APlayerController* NewPlayer) override;
    virtual void Logout(AController* Exiting) override;
    
    // Match flow
    UFUNCTION(BlueprintCallable, Category = "Mayah|Multiplayer")
    void StartEpisode(int32 EpisodeNumber);
    
    UPROPERTY(EditDefaultsOnly, Category = "Mayah|Multiplayer")
    int32 MaxPlayers = 4;
    
    UPROPERTY(EditDefaultsOnly, Category = "Mayah|Multiplayer")
    float PlayerRespawnDelay = 5.0f;
};
```

### Replication Strategy
- **Always Replicate**: Player health, position, core stats
- **Conditional Replicate**: Inventory items, creature states
- **Owner Only**: Input buffers, client predictions
- **Multicast Events**: Ritual completions, atmosphere changes

## Horror-Specific Systems

### Lighting Configuration
```cpp
// MayahLightingSubsystem.h
UCLASS()
class MAYAH_API UMayahLightingSubsystem : public UGameInstanceSubsystem
{
public:
    // Horror atmosphere controls
    UFUNCTION(BlueprintCallable, Category = "Mayah|Horror")
    void SetHorrorIntensity(float Intensity);
    
    UFUNCTION(BlueprintCallable, Category = "Mayah|Horror")
    void TriggerLightFlicker(FVector Location, float Radius, float Duration);
    
    UFUNCTION(BlueprintCallable, Category = "Mayah|Horror")
    void CreateSupernaturalDarkness(FVector Center, float Radius);
    
private:
    UPROPERTY()
    class ADirectionalLight* SunLight;
    
    UPROPERTY()
    TArray<class APointLight*> DynamicHorrorLights;
};
```

### Performance Budgets

| System | Target (60 FPS) | Target (30 FPS) |
|--------|-----------------|-----------------|
| Rendering | 11ms | 22ms |
| Game Thread | 4ms | 8ms |
| Networking | 1ms | 2ms |
| Audio | 1ms | 2ms |
| Physics | 1.5ms | 3ms |

## Build Configuration

### BuildGraph Script
```xml
<?xml version="1.0" encoding="utf-8"?>
<BuildGraph xmlns="http://www.epicgames.com/BuildGraph">
    <Agent Name="BuildAgent" Type="BuildMachine">
        <Node Name="Compile" Requires="">
            <Compile Target="MayahEditor" Platform="Win64" Configuration="Development"/>
        </Node>
        
        <Node Name="Cook" Requires="Compile">
            <Cook Project="Mayah" Platform="Win64" Configuration="Development"/>
        </Node>
        
        <Node Name="Package" Requires="Cook">
            <Stage Project="Mayah" Platform="Win64" Configuration="Development"/>
        </Node>
        
        <Node Name="Test" Requires="Compile">
            <Command Name="RunTests" Arguments="-ExecCmds=Automation RunTests Project.Mayah"/>
        </Node>
    </Agent>
</BuildGraph>
```

## Optimization Guidelines

### Level Streaming
- Use World Partition for school environments
- Load radius: 100m for detailed assets
- HLOD generation for distant school buildings
- Aggressive culling for horror atmosphere elements

### Texture Optimization
- 2K max for character textures
- 1K for environmental props
- 4K allowed for hero creatures only
- Texture streaming pool: 1000MB

### Network Optimization
- Update rates: 30Hz gameplay, 10Hz non-critical
- Relevancy distance: 50m for creatures, 100m for players
- Delta compression for transform updates
- Custom serialization for ritual states

## Platform-Specific Settings

### Steam Integration
```cpp
// MayahSteamSubsystem.cpp
void UMayahSteamSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    
    if (SteamAPI_Init())
    {
        // Initialize Steam features
        SteamUserStats()->RequestCurrentStats();
        SteamFriends()->SetRichPresence("steam_display", "#StatusInGame");
        
        // Set up callbacks
        OnLobbyCreatedCallback.Register(this, &UMayahSteamSubsystem::OnLobbyCreated);
        OnLobbyEnterCallback.Register(this, &UMayahSteamSubsystem::OnLobbyEnter);
    }
}
```

## Code Standards

### Naming Conventions
```cpp
// Classes
class AMayahPlayerController;     // A = Actor
class UMayahGameInstance;         // U = UObject
struct FMayahCreatureData;        // F = Struct
enum class EMayahHorrorLevel;     // E = Enum

// Functions
void SetPlayerHealth(float NewHealth);              // Actions
float GetPlayerHealth() const;                      // Getters
bool IsPlayerAlive() const;                        // Queries
void OnPlayerDeath(AMayahCharacter* DeadPlayer);  // Events/Delegates

// Variables
float PlayerHealth;                  // Member variables
float MaxPlayerHealth;              // Constants in PascalCase
int32 CurrentAmmoCount;             // Use int32, not int
FVector PlayerSpawnLocation;        // Unreal types preferred
```

### Blueprint Integration
- Expose key gameplay functions with `BlueprintCallable`
- Use `BlueprintImplementableEvent` for creature behaviors
- `BlueprintNativeEvent` for overrideable AI logic
- Keep C++ as source of truth for networking