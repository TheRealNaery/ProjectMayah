#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/DirectionalLight.h"
#include "Engine/PointLight.h"
#include "Components/AudioComponent.h"
#include "Sound/SoundCue.h"
#include "HorrorAtmosphereController.generated.h"

UENUM(BlueprintType)
enum class EHorrorEventType : uint8
{
    None            UMETA(DisplayName = "None"),
    LightFlicker    UMETA(DisplayName = "Light Flicker"),
    DoorSlam        UMETA(DisplayName = "Door Slam"),
    ObjectFall      UMETA(DisplayName = "Object Fall"),
    Whispers        UMETA(DisplayName = "Whispers"),
    ShadowMovement  UMETA(DisplayName = "Shadow Movement"),
    CreatureSound   UMETA(DisplayName = "Creature Sound")
};

UENUM(BlueprintType)
enum class EFearLevel : uint8
{
    Calm        UMETA(DisplayName = "Calm (0-25%)"),
    Uneasy      UMETA(DisplayName = "Uneasy (26-50%)"),
    Terrified   UMETA(DisplayName = "Terrified (51-75%)"),
    Panic       UMETA(DisplayName = "Panic (76-100%)")
};

USTRUCT(BlueprintType)
struct FHorrorEvent
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    EHorrorEventType EventType = EHorrorEventType::None;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    FVector Location = FVector::ZeroVector;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float Intensity = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float Duration = 3.0f;

    FHorrorEvent()
    {
        EventType = EHorrorEventType::None;
        Location = FVector::ZeroVector;
        Intensity = 1.0f;
        Duration = 3.0f;
    }
};

UCLASS()
class PROJECTMAYAH_API AHorrorAtmosphereController : public AActor
{
    GENERATED_BODY()

public:
    AHorrorAtmosphereController();

protected:
    virtual void BeginPlay() override;

    // Core atmosphere settings
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror|Settings")
    float BaseAmbientIntensity = 0.8f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror|Settings")
    float MinAmbientIntensity = 0.1f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror|Settings")
    float EventTriggerInterval = 90.0f; // Seconds between events

    // Audio components
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Horror|Audio")
    UAudioComponent* AmbientAudioComponent;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Horror|Audio")
    UAudioComponent* HorrorAudioComponent;

    // Sound assets
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror|Audio")
    USoundCue* BaseAmbientSound;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror|Audio")
    USoundCue* TensionMusic;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror|Audio")
    USoundCue* WhispersSound;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror|Audio")
    USoundCue* CreatureSound;

    // Lighting references
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror|Lighting")
    TArray<ADirectionalLight*> SceneLights;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Horror|Lighting")
    TArray<APointLight*> DynamicHorrorLights;

    // Current state
    UPROPERTY(BlueprintReadOnly, Replicated, Category = "Horror|State")
    float CurrentFearLevel = 0.2f;

    UPROPERTY(BlueprintReadOnly, Category = "Horror|State")
    EFearLevel CurrentFearCategory = EFearLevel::Calm;

public:
    virtual void Tick(float DeltaTime) override;

    // Main atmosphere control
    UFUNCTION(BlueprintCallable, Category = "Horror|Control")
    void SetFearLevel(float NewFearLevel);

    UFUNCTION(BlueprintPure, Category = "Horror|Control")
    float GetFearLevel() const { return CurrentFearLevel; }

    UFUNCTION(BlueprintPure, Category = "Horror|Control")
    EFearLevel GetFearCategory() const { return CurrentFearCategory; }

    // Event system
    UFUNCTION(BlueprintCallable, NetMulticast, Reliable, Category = "Horror|Events")
    void TriggerHorrorEvent(EHorrorEventType EventType, FVector Location, float Intensity = 1.0f);

    UFUNCTION(BlueprintCallable, Category = "Horror|Events")
    void ScheduleRandomEvent();

    // Specific atmosphere effects
    UFUNCTION(BlueprintCallable, Category = "Horror|Effects")
    void FlickerLights(float Duration = 2.0f, float Intensity = 0.5f);

    UFUNCTION(BlueprintCallable, Category = "Horror|Effects")
    void CreateSupernaturalDarkness(FVector Center, float Radius, float Duration = 10.0f);

    UFUNCTION(BlueprintCallable, Category = "Horror|Effects")
    void PlayMalayWhispers(FVector Location);

    UFUNCTION(BlueprintCallable, Category = "Horror|Effects")
    void UpdateAmbientIntensity();

    // Malaysian cultural elements
    UFUNCTION(BlueprintCallable, Category = "Horror|Cultural")
    void PlayPrayerCall(); // Temporary fear reduction

    UFUNCTION(BlueprintCallable, Category = "Horror|Cultural")
    void ShowProtectiveSymbols(FVector Location); // Safe zone creation

protected:
    // Network replication
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    // Event handlers
    UFUNCTION(BlueprintImplementableEvent, Category = "Horror|Events")
    void OnFearLevelChanged(float NewLevel, EFearLevel NewCategory);

    UFUNCTION(BlueprintImplementableEvent, Category = "Horror|Events")
    void OnHorrorEventTriggered(EHorrorEventType EventType, FVector Location, float Intensity);

    // Internal systems
    void UpdateLightingBasedOnFear();
    void UpdateAudioBasedOnFear();
    EFearLevel CalculateFearCategory(float FearLevel) const;

private:
    // Timing
    float LastEventTime = 0.0f;
    float EventVariation = 30.0f; // +/- 30 seconds variation

    // Effect tracking
    TArray<FHorrorEvent> ActiveEvents;
    
    // Original lighting values for restoration
    TMap<ADirectionalLight*, float> OriginalLightIntensities;
    TMap<APointLight*, float> OriginalPointLightIntensities;

    // Constants
    static constexpr float FEAR_CALM_THRESHOLD = 0.25f;
    static constexpr float FEAR_UNEASY_THRESHOLD = 0.50f;
    static constexpr float FEAR_TERRIFIED_THRESHOLD = 0.75f;
};