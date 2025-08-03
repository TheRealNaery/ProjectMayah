#include "PontianakCreature.h"
#include "MayahPlayerCharacter.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Perception/PawnSensingComponent.h"
#include "Components/AudioComponent.h"
#include "Sound/SoundCue.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"

APontianakCreature::APontianakCreature()
{
    PrimaryActorTick.bCanEverTick = true;
    bReplicates = true;

    // Set up pawn sensing
    PawnSensingComponent = CreateDefaultSubobject<UPawnSensingComponent>(TEXT("PawnSensing"));
    PawnSensingComponent->SightRadius = SightRadius;
    PawnSensingComponent->HearingThreshold = 1.0f;
    PawnSensingComponent->LOSHearingThreshold = 1.5f;
    PawnSensingComponent->SensingInterval = 0.2f;
    PawnSensingComponent->SetPeripheralVisionAngle(90.0f);

    // Bind sensing events
    PawnSensingComponent->OnSeePawn.AddDynamic(this, &APontianakCreature::OnPlayerSeen);
    PawnSensingComponent->OnHearNoise.AddDynamic(this, &APontianakCreature::OnPlayerHeard);

    // Create audio components
    VoiceComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("VoiceAudio"));
    VoiceComponent->SetupAttachment(RootComponent);

    AmbientComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("AmbientAudio"));
    AmbientComponent->SetupAttachment(RootComponent);

    // Set initial state
    CurrentState = EPontianakState::Dormant;
    CurrentForm = EPontianakForm::Beautiful;
    CreatureHealth = 100.0f;

    // Configure movement
    GetCharacterMovement()->MaxWalkSpeed = MovementSpeed;
}

void APontianakCreature::BeginPlay()
{
    Super::BeginPlay();

    UE_LOG(LogTemp, Warning, TEXT("Pontianak creature spawned - waiting for players"));

    // Start in dormant state
    ChangeState(EPontianakState::Dormant);
}

void APontianakCreature::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (HasAuthority())
    {
        UpdateBehaviorBasedOnState(DeltaTime);
        
        // Update timers
        StalkingTimer += DeltaTime;
        AttackCooldown = FMath::Max(0.0f, AttackCooldown - DeltaTime);
        SoundCooldown = FMath::Max(0.0f, SoundCooldown - DeltaTime);
    }
}

void APontianakCreature::ChangeState(EPontianakState NewState)
{
    if (CurrentState == NewState) return;

    EPontianakState OldState = CurrentState;
    CurrentState = NewState;
    StateChangeTime = GetWorld()->GetTimeSeconds();

    UE_LOG(LogTemp, Warning, TEXT("Pontianak state changed: %s -> %s"), 
        *UEnum::GetValueAsString(OldState), 
        *UEnum::GetValueAsString(NewState));

    // State-specific setup
    switch (NewState)
    {
        case EPontianakState::Dormant:
            GetCharacterMovement()->MaxWalkSpeed = 0.0f;
            break;
            
        case EPontianakState::Hunting:
            GetCharacterMovement()->MaxWalkSpeed = MovementSpeed * 0.8f;
            ChangeForm(EPontianakForm::Beautiful);
            break;
            
        case EPontianakState::Stalking:
            GetCharacterMovement()->MaxWalkSpeed = MovementSpeed * 0.6f;
            StalkingTimer = 0.0f;
            break;
            
        case EPontianakState::Attacking:
            GetCharacterMovement()->MaxWalkSpeed = MovementSpeed * 1.2f;
            ChangeForm(EPontianakForm::Monstrous);
            break;
            
        case EPontianakState::Retreating:
            GetCharacterMovement()->MaxWalkSpeed = MovementSpeed * 1.5f;
            break;
            
        case EPontianakState::Banished:
            GetCharacterMovement()->MaxWalkSpeed = 0.0f;
            SetActorHiddenInGame(true);
            SetActorEnableCollision(false);
            break;
    }

    OnStateChanged(OldState, NewState);
    PlayAppropriateSound();
}

void APontianakCreature::ChangeForm(EPontianakForm NewForm)
{
    if (CurrentForm == NewForm) return;

    EPontianakForm OldForm = CurrentForm;
    CurrentForm = NewForm;

    UE_LOG(LogTemp, Warning, TEXT("Pontianak form changed: %s -> %s"), 
        *UEnum::GetValueAsString(OldForm), 
        *UEnum::GetValueAsString(NewForm));

    OnFormChanged(OldForm, NewForm);
}

void APontianakCreature::StartHunting()
{
    if (CurrentState == EPontianakState::Dormant)
    {
        ChangeState(EPontianakState::Hunting);
        UE_LOG(LogTemp, Warning, TEXT("Pontianak begins hunting"));
    }
}

void APontianakCreature::BeginStalking(AActor* Target)
{
    if (!Target) return;

    CurrentTarget = Target;
    LastKnownPlayerLocation = Target->GetActorLocation();
    ChangeState(EPontianakState::Stalking);
    
    UE_LOG(LogTemp, Warning, TEXT("Pontianak begins stalking player"));
}

void APontianakCreature::AttemptAttack(AActor* Target)
{
    if (!Target || AttackCooldown > 0.0f) return;

    if (IsPlayerProtected(Target))
    {
        UE_LOG(LogTemp, Warning, TEXT("Player is protected - Pontianak retreats"));
        Retreat();
        return;
    }

    float DistanceToTarget = GetDistanceToPlayer(Target);
    if (DistanceToTarget <= AttackRange)
    {
        ChangeState(EPontianakState::Attacking);
        DealDamageToPlayer(Target);
        AttackCooldown = ATTACK_COOLDOWN_TIME;
        
        UE_LOG(LogTemp, Warning, TEXT("Pontianak attacks player!"));
    }
}

void APontianakCreature::Retreat()
{
    ChangeState(EPontianakState::Retreating);
    CurrentTarget = nullptr;
    
    // Move away from players
    TArray<AActor*> Players;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), AMayahPlayerCharacter::StaticClass(), Players);
    
    if (Players.Num() > 0)
    {
        FVector RetreatDirection = FVector::ZeroVector;
        for (AActor* Player : Players)
        {
            FVector DirectionFromPlayer = GetActorLocation() - Player->GetActorLocation();
            DirectionFromPlayer.Normalize();
            RetreatDirection += DirectionFromPlayer;
        }
        
        RetreatDirection.Normalize();
        FVector RetreatLocation = GetActorLocation() + (RetreatDirection * 1000.0f);
        
        // TODO: Use AI to move to retreat location
        UE_LOG(LogTemp, Warning, TEXT("Pontianak retreating to: %s"), *RetreatLocation.ToString());
    }
}

void APontianakCreature::ReactToSharpObject(FVector ObjectLocation)
{
    float Distance = FVector::Dist(GetActorLocation(), ObjectLocation);
    if (Distance <= SharpObjectFearRadius)
    {
        UE_LOG(LogTemp, Warning, TEXT("Pontianak fears sharp object - fleeing"));
        Retreat();
    }
}

void APontianakCreature::ReactToHolyWater(FVector Location)
{
    float Distance = FVector::Dist(GetActorLocation(), Location);
    if (Distance <= HolyWaterBanishRadius)
    {
        UE_LOG(LogTemp, Warning, TEXT("Holy water used - Pontianak temporarily banished"));
        BanishCreature();
    }
}

void APontianakCreature::ReactToPrayer(FVector PrayerLocation)
{
    float Distance = FVector::Dist(GetActorLocation(), PrayerLocation);
    if (Distance <= PrayerProtectionRadius)
    {
        UE_LOG(LogTemp, Warning, TEXT("Prayer creates protective barrier"));
        if (CurrentState == EPontianakState::Attacking || CurrentState == EPontianakState::Stalking)
        {
            Retreat();
        }
    }
}

void APontianakCreature::BanishCreature()
{
    ChangeState(EPontianakState::Banished);
    OnCreatureBanished();
    
    // Respawn after delay (for testing)
    FTimerHandle RespawnTimer;
    GetWorld()->GetTimerManager().SetTimer(RespawnTimer, [this]()
    {
        SetActorHiddenInGame(false);
        SetActorEnableCollision(true);
        CreatureHealth = 100.0f;
        ChangeState(EPontianakState::Dormant);
        ChangeForm(EPontianakForm::Beautiful);
        UE_LOG(LogTemp, Warning, TEXT("Pontianak has respawned"));
    }, 30.0f, false); // Respawn after 30 seconds
}

void APontianakCreature::OnPlayerSeen(APawn* SeenPawn)
{
    if (!SeenPawn || !HasAuthority()) return;

    AMayahPlayerCharacter* Player = Cast<AMayahPlayerCharacter>(SeenPawn);
    if (!Player || !Player->IsPlayerAlive()) return;

    UE_LOG(LogTemp, Warning, TEXT("Pontianak spotted player: %s"), *Player->GetName());

    LastKnownPlayerLocation = Player->GetActorLocation();
    LastSightingTime = GetWorld()->GetTimeSeconds();
    
    OnPlayerDetected(Player);

    // State transitions based on current state
    switch (CurrentState)
    {
        case EPontianakState::Dormant:
            StartHunting();
            break;
            
        case EPontianakState::Hunting:
            BeginStalking(Player);
            break;
            
        case EPontianakState::Stalking:
            CurrentTarget = Player;
            break;
    }

    // Increase player's fear
    Player->AddFear(0.15f); // 15% fear increase when spotted
}

void APontianakCreature::OnPlayerHeard(APawn* HeardPawn, const FVector& Location, float Volume)
{
    if (!HeardPawn || !HasAuthority()) return;

    AMayahPlayerCharacter* Player = Cast<AMayahPlayerCharacter>(HeardPawn);
    if (!Player || !Player->IsPlayerAlive()) return;

    UE_LOG(LogTemp, Log, TEXT("Pontianak heard player at: %s"), *Location.ToString());

    if (CurrentState == EPontianakState::Dormant && Volume > 0.5f)
    {
        // Loud noise can wake up dormant Pontianak
        StartHunting();
    }
    else if (CurrentState == EPontianakState::Hunting)
    {
        LastKnownPlayerLocation = Location;
    }
}

void APontianakCreature::DealDamageToPlayer(AActor* Player)
{
    if (AMayahPlayerCharacter* MayahPlayer = Cast<AMayahPlayerCharacter>(Player))
    {
        MayahPlayer->TakeDamageSimple(AttackDamage);
        UE_LOG(LogTemp, Warning, TEXT("Pontianak dealt %.1f damage to player"), AttackDamage);
    }
}

void APontianakCreature::TakeDamageFromPlayer(float Damage)
{
    CreatureHealth = FMath::Max(0.0f, CreatureHealth - Damage);
    
    if (CreatureHealth <= 0.0f)
    {
        BanishCreature();
    }
    else if (Damage > 20.0f) // High damage causes retreat
    {
        Retreat();
    }
    
    UE_LOG(LogTemp, Warning, TEXT("Pontianak took %.1f damage, health: %.1f"), Damage, CreatureHealth);
}

void APontianakCreature::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    
    DOREPLIFETIME(APontianakCreature, CurrentState);
    DOREPLIFETIME(APontianakCreature, CurrentForm);
    DOREPLIFETIME(APontianakCreature, CreatureHealth);
}

void APontianakCreature::UpdateBehaviorBasedOnState(float DeltaTime)
{
    switch (CurrentState)
    {
        case EPontianakState::Stalking:
            if (CurrentTarget && StalkingTimer >= STALKING_DURATION)
            {
                AttemptAttack(CurrentTarget);
            }
            break;
            
        case EPontianakState::Attacking:
            if (CurrentTarget)
            {
                float Distance = GetDistanceToPlayer(CurrentTarget);
                if (Distance > AttackRange * 2.0f)
                {
                    // Player escaped, return to hunting
                    ChangeState(EPontianakState::Hunting);
                }
            }
            break;
            
        case EPontianakState::Retreating:
            // Return to hunting after retreating for a while
            if (GetWorld()->GetTimeSeconds() - StateChangeTime > 10.0f)
            {
                ChangeState(EPontianakState::Hunting);
            }
            break;
    }
}

void APontianakCreature::PlayAppropriateSound()
{
    if (SoundCooldown > 0.0f || !VoiceComponent) return;

    USoundCue* SoundToPlay = nullptr;

    switch (CurrentForm)
    {
        case EPontianakForm::Beautiful:
            if (BeautifulLaughSound)
                SoundToPlay = BeautifulLaughSound;
            break;
            
        case EPontianakForm::Monstrous:
            if (CurrentState == EPontianakState::Attacking && MonstrousScreamSound)
                SoundToPlay = MonstrousScreamSound;
            else if (MalayLamentSound)
                SoundToPlay = MalayLamentSound;
            break;
    }

    if (SoundToPlay)
    {
        VoiceComponent->SetSound(SoundToPlay);
        VoiceComponent->Play();
        SoundCooldown = SOUND_INTERVAL;
    }

    // Play ambient floral scent sound when in beautiful form
    if (CurrentForm == EPontianakForm::Beautiful && FlowerScentSound && AmbientComponent)
    {
        if (!AmbientComponent->IsPlaying())
        {
            AmbientComponent->SetSound(FlowerScentSound);
            AmbientComponent->Play();
        }
    }
    else if (AmbientComponent->IsPlaying())
    {
        AmbientComponent->Stop();
    }
}

bool APontianakCreature::IsPlayerProtected(AActor* Player) const
{
    // TODO: Check for protective items, salt circles, prayers, etc.
    // This would integrate with the game's protection system
    return false;
}

float APontianakCreature::GetDistanceToPlayer(AActor* Player) const
{
    if (!Player) return FLT_MAX;
    return FVector::Dist(GetActorLocation(), Player->GetActorLocation());
}