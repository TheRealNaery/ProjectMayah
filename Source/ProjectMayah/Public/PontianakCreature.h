#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Perception/PawnSensingComponent.h"
#include "Components/AudioComponent.h"
#include "Sound/SoundCue.h"
#include "PontianakCreature.generated.h"

UENUM(BlueprintType)
enum class EPontianakState : uint8
{
    Dormant         UMETA(DisplayName = "Dormant"),
    Hunting         UMETA(DisplayName = "Hunting"),
    Stalking        UMETA(DisplayName = "Stalking"),
    Attacking       UMETA(DisplayName = "Attacking"),
    Retreating      UMETA(DisplayName = "Retreating"),
    Banished        UMETA(DisplayName = "Banished")
};

UENUM(BlueprintType)
enum class EPontianakForm : uint8
{
    Beautiful       UMETA(DisplayName = "Beautiful Woman"),
    Transitioning   UMETA(DisplayName = "Transitioning"),
    Monstrous       UMETA(DisplayName = "Monstrous Form")
};

UCLASS()
class PROJECTMAYAH_API APontianakCreature : public ACharacter
{
    GENERATED_BODY()

public:
    APontianakCreature();

protected:
    virtual void BeginPlay() override;

    // Core components
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Pontianak|Senses")
    UPawnSensingComponent* PawnSensingComponent;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Pontianak|Audio")
    UAudioComponent* VoiceComponent;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Pontianak|Audio")
    UAudioComponent* AmbientComponent;

    // Current state
    UPROPERTY(BlueprintReadOnly, Replicated, Category = "Pontianak|State")
    EPontianakState CurrentState = EPontianakState::Dormant;

    UPROPERTY(BlueprintReadOnly, Replicated, Category = "Pontianak|State")
    EPontianakForm CurrentForm = EPontianakForm::Beautiful;

    UPROPERTY(BlueprintReadOnly, Replicated, Category = "Pontianak|State")
    float CreatureHealth = 100.0f;

    // Behavior settings
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pontianak|Behavior")
    float SightRadius = 1500.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pontianak|Behavior")
    float HearingRadius = 2000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pontianak|Behavior")
    float AttackRange = 200.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pontianak|Behavior")
    float StalkingDistance = 800.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pontianak|Behavior")
    float MovementSpeed = 300.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pontianak|Behavior")
    float AttackDamage = 25.0f;

    // Cultural elements
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pontianak|Cultural")
    float SharpObjectFearRadius = 500.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pontianak|Cultural")
    float HolyWaterBanishRadius = 300.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pontianak|Cultural")
    float PrayerProtectionRadius = 400.0f;

    // Audio assets
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pontianak|Audio")
    USoundCue* BeautifulLaughSound;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pontianak|Audio")
    USoundCue* MonstrousScreamSound;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pontianak|Audio")
    USoundCue* MalayLamentSound; // "Anak... anak ku..."

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pontianak|Audio")
    USoundCue* FlowerScentSound; // Ambient floral scent indicator

public:
    virtual void Tick(float DeltaTime) override;

    // State management
    UFUNCTION(BlueprintCallable, Category = "Pontianak|State")
    void ChangeState(EPontianakState NewState);

    UFUNCTION(BlueprintCallable, Category = "Pontianak|State")
    void ChangeForm(EPontianakForm NewForm);

    UFUNCTION(BlueprintPure, Category = "Pontianak|State")
    EPontianakState GetCurrentState() const { return CurrentState; }

    UFUNCTION(BlueprintPure, Category = "Pontianak|State")
    EPontianakForm GetCurrentForm() const { return CurrentForm; }

    // AI behavior
    UFUNCTION(BlueprintCallable, Category = "Pontianak|AI")
    void StartHunting();

    UFUNCTION(BlueprintCallable, Category = "Pontianak|AI")
    void BeginStalking(AActor* Target);

    UFUNCTION(BlueprintCallable, Category = "Pontianak|AI")
    void AttemptAttack(AActor* Target);

    UFUNCTION(BlueprintCallable, Category = "Pontianak|AI")
    void Retreat();

    // Cultural weakness system
    UFUNCTION(BlueprintCallable, Category = "Pontianak|Cultural")
    void ReactToSharpObject(FVector ObjectLocation);

    UFUNCTION(BlueprintCallable, Category = "Pontianak|Cultural")
    void ReactToHolyWater(FVector Location);

    UFUNCTION(BlueprintCallable, Category = "Pontianak|Cultural")
    void ReactToPrayer(FVector PrayerLocation);

    UFUNCTION(BlueprintCallable, Category = "Pontianak|Cultural")
    void BanishCreature();

    // Player detection
    UFUNCTION()
    void OnPlayerSeen(APawn* SeenPawn);

    UFUNCTION()
    void OnPlayerHeard(APawn* HeardPawn, const FVector& Location, float Volume);

    // Combat
    UFUNCTION(BlueprintCallable, Category = "Pontianak|Combat")
    void DealDamageToPlayer(AActor* Player);

    UFUNCTION(BlueprintCallable, Category = "Pontianak|Combat")
    void TakeDamageFromPlayer(float Damage);

protected:
    // Network replication
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    // Blueprint events
    UFUNCTION(BlueprintImplementableEvent, Category = "Pontianak|Events")
    void OnStateChanged(EPontianakState OldState, EPontianakState NewState);

    UFUNCTION(BlueprintImplementableEvent, Category = "Pontianak|Events")
    void OnFormChanged(EPontianakForm OldForm, EPontianakForm NewForm);

    UFUNCTION(BlueprintImplementableEvent, Category = "Pontianak|Events")
    void OnPlayerDetected(AActor* Player);

    UFUNCTION(BlueprintImplementableEvent, Category = "Pontianak|Events")
    void OnCreatureBanished();

    // Internal behavior
    void UpdateBehaviorBasedOnState(float DeltaTime);
    void PlayAppropriateSound();
    bool IsPlayerProtected(AActor* Player) const;
    float GetDistanceToPlayer(AActor* Player) const;

private:
    // Tracking
    AActor* CurrentTarget = nullptr;
    FVector LastKnownPlayerLocation = FVector::ZeroVector;
    float LastSightingTime = 0.0f;
    float StateChangeTime = 0.0f;
    
    // Timers
    float StalkingTimer = 0.0f;
    float AttackCooldown = 0.0f;
    float SoundCooldown = 0.0f;

    // Constants
    static constexpr float STALKING_DURATION = 30.0f; // Stalk for 30 seconds before attacking
    static constexpr float ATTACK_COOLDOWN_TIME = 5.0f; // 5 seconds between attacks
    static constexpr float SOUND_INTERVAL = 10.0f; // Play sounds every 10 seconds
    static constexpr float SIGHT_MEMORY_TIME = 15.0f; // Remember player location for 15 seconds
};