#include "MayahPlayerCharacter.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/InputComponent.h"
#include "GameFramework/InputSettings.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "Net/UnrealNetwork.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"

AMayahPlayerCharacter::AMayahPlayerCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    // Set size for collision capsule
    GetCapsuleComponent()->InitCapsuleSize(55.f, 96.0f);

    // Create a CameraComponent
    FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("FirstPersonCamera"));
    FirstPersonCameraComponent->SetupAttachment(GetCapsuleComponent());
    FirstPersonCameraComponent->SetRelativeLocation(FVector(-39.56f, 1.75f, 64.f)); // Position the camera
    FirstPersonCameraComponent->bUsePawnControlRotation = true;

    // Initialize horror-specific values
    PersonalFearLevel = 0.0f;
    MaxFearLevel = 1.0f;
    bHasFlashlight = true;
    bFlashlightOn = false;
    FlashlightBattery = 100.0f;

    // Initialize health
    Health = MaxHealth;
    bIsAlive = true;

    // Set replication
    bReplicates = true;
    SetReplicateMovement(true);
}

void AMayahPlayerCharacter::BeginPlay()
{
    Super::BeginPlay();

    // Add Input Mapping Context
    if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PlayerController->GetLocalPlayer()))
        {
            if (DefaultMappingContext)
            {
                Subsystem->AddMappingContext(DefaultMappingContext, 0);
            }
        }
    }

    UE_LOG(LogTemp, Warning, TEXT("Mayah Player Character spawned"));
}

void AMayahPlayerCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (bIsAlive)
    {
        UpdateFlashlightBattery(DeltaTime);
        UpdateFearDecay(DeltaTime);
    }
}

void AMayahPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    // Set up action bindings
    if (UEnhancedInputComponent* EnhancedInputComponent = CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
    {
        if (JumpAction)
        {
            EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Triggered, this, &ACharacter::Jump);
            EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ACharacter::StopJumping);
        }

        if (MoveAction)
        {
            EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &AMayahPlayerCharacter::Move);
        }

        if (LookAction)
        {
            EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &AMayahPlayerCharacter::Look);
        }

        if (InteractAction)
        {
            EnhancedInputComponent->BindAction(InteractAction, ETriggerEvent::Triggered, this, &AMayahPlayerCharacter::Interact);
        }

        if (FlashlightAction)
        {
            EnhancedInputComponent->BindAction(FlashlightAction, ETriggerEvent::Triggered, this, &AMayahPlayerCharacter::ToggleFlashlight);
        }
    }
}

void AMayahPlayerCharacter::Move(const FInputActionValue& Value)
{
    if (!bIsAlive) return;

    FVector2D MovementVector = Value.Get<FVector2D>();

    if (Controller != nullptr)
    {
        AddMovementInput(GetActorForwardVector(), MovementVector.Y);
        AddMovementInput(GetActorRightVector(), MovementVector.X);
    }
}

void AMayahPlayerCharacter::Look(const FInputActionValue& Value)
{
    if (!bIsAlive) return;

    FVector2D LookAxisVector = Value.Get<FVector2D>();

    if (Controller != nullptr)
    {
        AddControllerYawInput(LookAxisVector.X);
        AddControllerPitchInput(LookAxisVector.Y);
    }
}

void AMayahPlayerCharacter::Interact(const FInputActionValue& Value)
{
    if (!bIsAlive) return;

    UE_LOG(LogTemp, Warning, TEXT("Player attempting to interact"));
    
    // TODO: Implement interaction system for:
    // - Picking up protective items (salt, holy water, etc.)
    // - Opening doors
    // - Examining clues
    // - Performing rituals
}

void AMayahPlayerCharacter::ToggleFlashlight(const FInputActionValue& Value)
{
    if (!bIsAlive || !bHasFlashlight) return;

    // Only toggle if we have battery
    if (FlashlightBattery > 0.0f || bFlashlightOn)
    {
        bFlashlightOn = !bFlashlightOn;
        OnFlashlightToggled(bFlashlightOn);
        
        UE_LOG(LogTemp, Warning, TEXT("Flashlight toggled: %s"), 
            bFlashlightOn ? TEXT("ON") : TEXT("OFF"));
    }
}

void AMayahPlayerCharacter::AddFear(float FearAmount)
{
    float OldFear = PersonalFearLevel;
    PersonalFearLevel = FMath::Clamp(PersonalFearLevel + FearAmount, 0.0f, MaxFearLevel);
    
    if (HasAuthority())
    {
        ServerUpdateFear(PersonalFearLevel);
    }
    
    if (PersonalFearLevel != OldFear)
    {
        OnFearLevelChanged(PersonalFearLevel);
        UE_LOG(LogTemp, Warning, TEXT("Fear increased: %.2f"), PersonalFearLevel);
    }
}

void AMayahPlayerCharacter::ReduceFear(float FearAmount)
{
    float OldFear = PersonalFearLevel;
    PersonalFearLevel = FMath::Clamp(PersonalFearLevel - FearAmount, 0.0f, MaxFearLevel);
    
    if (HasAuthority())
    {
        ServerUpdateFear(PersonalFearLevel);
    }
    
    if (PersonalFearLevel != OldFear)
    {
        OnFearLevelChanged(PersonalFearLevel);
        UE_LOG(LogTemp, Log, TEXT("Fear reduced: %.2f"), PersonalFearLevel);
    }
}

float AMayahPlayerCharacter::TakeDamage(float DamageAmount, const FDamageEvent& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
    if (!bIsAlive) return 0.0f;

    float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);
    
    Health = FMath::Clamp(Health - ActualDamage, 0.0f, MaxHealth);
    
    if (Health <= 0.0f)
    {
        bIsAlive = false;
        MulticastPlayerDeath();
    }

    // Taking damage increases fear
    AddFear(ActualDamage * 0.01f); // 1% fear per damage point
    
    return ActualDamage;
}

void AMayahPlayerCharacter::TakeDamageSimple(float DamageAmount)
{
    if (!bIsAlive) return;

    Health = FMath::Clamp(Health - DamageAmount, 0.0f, MaxHealth);
    
    if (Health <= 0.0f)
    {
        bIsAlive = false;
        MulticastPlayerDeath();
    }

    // Taking damage increases fear
    AddFear(DamageAmount * 0.01f); // 1% fear per damage point
}

void AMayahPlayerCharacter::Heal(float HealAmount)
{
    if (!bIsAlive) return;

    Health = FMath::Clamp(Health + HealAmount, 0.0f, MaxHealth);
    
    // Healing reduces fear slightly
    ReduceFear(HealAmount * 0.005f); // 0.5% fear reduction per heal point
}

void AMayahPlayerCharacter::ServerUpdateFear_Implementation(float NewFearLevel)
{
    PersonalFearLevel = FMath::Clamp(NewFearLevel, 0.0f, MaxFearLevel);
}

void AMayahPlayerCharacter::MulticastPlayerDeath_Implementation()
{
    bIsAlive = false;
    OnPlayerDeath();
    
    UE_LOG(LogTemp, Warning, TEXT("Player has died"));
}

void AMayahPlayerCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    
    DOREPLIFETIME(AMayahPlayerCharacter, Health);
    DOREPLIFETIME(AMayahPlayerCharacter, bIsAlive);
}

void AMayahPlayerCharacter::UpdateFlashlightBattery(float DeltaTime)
{
    if (bFlashlightOn && FlashlightBattery > 0.0f)
    {
        FlashlightBattery = FMath::Clamp(FlashlightBattery - (FLASHLIGHT_DRAIN_RATE * DeltaTime), 0.0f, 100.0f);
        
        if (FlashlightBattery <= 0.0f)
        {
            bFlashlightOn = false;
            OnFlashlightToggled(false);
            UE_LOG(LogTemp, Warning, TEXT("Flashlight battery depleted"));
        }
    }
}

void AMayahPlayerCharacter::UpdateFearDecay(float DeltaTime)
{
    if (PersonalFearLevel > 0.0f)
    {
        float OldFear = PersonalFearLevel;
        PersonalFearLevel = FMath::Clamp(PersonalFearLevel - (FEAR_DECAY_RATE * DeltaTime), 0.0f, MaxFearLevel);
        
        if (PersonalFearLevel != OldFear && HasAuthority())
        {
            ServerUpdateFear(PersonalFearLevel);
        }
    }
}