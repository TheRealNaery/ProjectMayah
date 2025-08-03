#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "InputActionValue.h"
#include "MayahPlayerCharacter.generated.h"

class UInputMappingContext;
class UInputAction;

UCLASS()
class PROJECTMAYAH_API AMayahPlayerCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AMayahPlayerCharacter();

protected:
    virtual void BeginPlay() override;

    // Camera
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = Camera, meta = (AllowPrivateAccess = "true"))
    UCameraComponent* FirstPersonCameraComponent;

    // Input Actions
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
    UInputMappingContext* DefaultMappingContext;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
    UInputAction* JumpAction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
    UInputAction* MoveAction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
    UInputAction* LookAction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
    UInputAction* InteractAction;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = Input, meta = (AllowPrivateAccess = "true"))
    UInputAction* FlashlightAction;

    // Horror-specific properties
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mayah|Horror")
    float PersonalFearLevel = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mayah|Horror")
    float MaxFearLevel = 1.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mayah|Horror")
    bool bHasFlashlight = true;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mayah|Horror")
    bool bFlashlightOn = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mayah|Horror")
    float FlashlightBattery = 100.0f;

    // Health system
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Replicated, Category = "Mayah|Health")
    float Health = 100.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Mayah|Health")
    float MaxHealth = 100.0f;

    UPROPERTY(BlueprintReadOnly, Replicated, Category = "Mayah|Health")
    bool bIsAlive = true;

public:
    virtual void Tick(float DeltaTime) override;
    virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

    // Input callbacks
    void Move(const FInputActionValue& Value);
    void Look(const FInputActionValue& Value);
    void Interact(const FInputActionValue& Value);
    void ToggleFlashlight(const FInputActionValue& Value);

    // Horror system functions
    UFUNCTION(BlueprintCallable, Category = "Mayah|Horror")
    void AddFear(float FearAmount);

    UFUNCTION(BlueprintCallable, Category = "Mayah|Horror")
    void ReduceFear(float FearAmount);

    UFUNCTION(BlueprintPure, Category = "Mayah|Horror")
    float GetFearLevel() const { return PersonalFearLevel; }

    UFUNCTION(BlueprintPure, Category = "Mayah|Horror")
    bool IsFlashlightOn() const { return bFlashlightOn; }

    // Health system
    virtual float TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;
    
    UFUNCTION(BlueprintCallable, Category = "Mayah|Health")
    void TakeDamageSimple(float DamageAmount);

    UFUNCTION(BlueprintCallable, Category = "Mayah|Health")
    void Heal(float HealAmount);

    UFUNCTION(BlueprintPure, Category = "Mayah|Health")
    bool IsPlayerAlive() const { return bIsAlive; }

    // Multiplayer functions
    UFUNCTION(Server, Reliable, Category = "Mayah|Multiplayer")
    void ServerUpdateFear(float NewFearLevel);

    UFUNCTION(NetMulticast, Reliable, Category = "Mayah|Multiplayer")
    void MulticastPlayerDeath();

protected:
    // Network replication
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    // Fear effects
    UFUNCTION(BlueprintImplementableEvent, Category = "Mayah|Horror")
    void OnFearLevelChanged(float NewFearLevel);

    UFUNCTION(BlueprintImplementableEvent, Category = "Mayah|Horror")
    void OnFlashlightToggled(bool bNewState);

    UFUNCTION(BlueprintImplementableEvent, Category = "Mayah|Health")
    void OnPlayerDeath();

private:
    // Internal systems
    void UpdateFlashlightBattery(float DeltaTime);
    void UpdateFearDecay(float DeltaTime);

    // Constants
    static constexpr float FEAR_DECAY_RATE = 0.1f; // Fear decays by 10% per second naturally
    static constexpr float FLASHLIGHT_DRAIN_RATE = 2.0f; // 2% battery per second
};