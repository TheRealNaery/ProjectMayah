#include "HorrorAtmosphereController.h"
#include "Engine/World.h"
#include "Engine/DirectionalLight.h"
#include "Engine/PointLight.h"
#include "Components/LightComponent.h"
#include "Components/AudioComponent.h"
#include "Sound/SoundCue.h"
#include "Kismet/GameplayStatics.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"

AHorrorAtmosphereController::AHorrorAtmosphereController()
{
    PrimaryActorTick.bCanEverTick = true;
    bReplicates = true;
    bAlwaysRelevant = true;

    // Create audio components
    AmbientAudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("AmbientAudio"));
    RootComponent = AmbientAudioComponent;

    HorrorAudioComponent = CreateDefaultSubobject<UAudioComponent>(TEXT("HorrorAudio"));
    HorrorAudioComponent->SetupAttachment(RootComponent);

    // Initialize values
    CurrentFearLevel = 0.2f;
    CurrentFearCategory = EFearLevel::Calm;
    LastEventTime = 0.0f;
}

void AHorrorAtmosphereController::BeginPlay()
{
    Super::BeginPlay();

    UE_LOG(LogTemp, Warning, TEXT("Horror Atmosphere Controller initialized"));

    // Find all lights in the scene
    TArray<AActor*> FoundLights;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), ADirectionalLight::StaticClass(), FoundLights);
    
    for (AActor* Light : FoundLights)
    {
        if (ADirectionalLight* DirLight = Cast<ADirectionalLight>(Light))
        {
            SceneLights.Add(DirLight);
            // Store original intensity
            if (DirLight->GetLightComponent())
            {
                OriginalLightIntensities.Add(DirLight, DirLight->GetLightComponent()->Intensity);
            }
        }
    }

    // Find point lights
    TArray<AActor*> FoundPointLights;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), APointLight::StaticClass(), FoundPointLights);
    
    for (AActor* Light : FoundPointLights)
    {
        if (APointLight* PointLight = Cast<APointLight>(Light))
        {
            DynamicHorrorLights.Add(PointLight);
            if (PointLight->GetLightComponent())
            {
                OriginalPointLightIntensities.Add(PointLight, PointLight->GetLightComponent()->Intensity);
            }
        }
    }

    // Start ambient audio
    if (BaseAmbientSound && AmbientAudioComponent)
    {
        AmbientAudioComponent->SetSound(BaseAmbientSound);
        AmbientAudioComponent->Play();
    }

    // Schedule first random event
    ScheduleRandomEvent();
}

void AHorrorAtmosphereController::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    // Check for scheduled events
    float CurrentTime = GetWorld()->GetTimeSeconds();
    if (CurrentTime - LastEventTime >= EventTriggerInterval)
    {
        if (CurrentFearLevel > FEAR_CALM_THRESHOLD)
        {
            ScheduleRandomEvent();
        }
        LastEventTime = CurrentTime;
    }

    // Update atmosphere effects
    UpdateAmbientIntensity();
}

void AHorrorAtmosphereController::SetFearLevel(float NewFearLevel)
{
    float OldFearLevel = CurrentFearLevel;
    CurrentFearLevel = FMath::Clamp(NewFearLevel, 0.0f, 1.0f);
    
    EFearLevel NewCategory = CalculateFearCategory(CurrentFearLevel);
    bool bCategoryChanged = (NewCategory != CurrentFearCategory);
    CurrentFearCategory = NewCategory;

    if (OldFearLevel != CurrentFearLevel || bCategoryChanged)
    {
        UpdateLightingBasedOnFear();
        UpdateAudioBasedOnFear();
        
        OnFearLevelChanged(CurrentFearLevel, CurrentFearCategory);
        
        UE_LOG(LogTemp, Warning, TEXT("Fear level changed: %.2f (%s)"), 
            CurrentFearLevel, 
            *UEnum::GetValueAsString(CurrentFearCategory));
    }
}

void AHorrorAtmosphereController::TriggerHorrorEvent_Implementation(EHorrorEventType EventType, FVector Location, float Intensity)
{
    UE_LOG(LogTemp, Warning, TEXT("Horror event triggered: %s at location %s"), 
        *UEnum::GetValueAsString(EventType), 
        *Location.ToString());

    switch (EventType)
    {
        case EHorrorEventType::LightFlicker:
            FlickerLights(2.0f + Intensity, 0.3f * Intensity);
            break;
            
        case EHorrorEventType::Whispers:
            PlayMalayWhispers(Location);
            break;
            
        case EHorrorEventType::DoorSlam:
            // TODO: Implement door slam effect
            UE_LOG(LogTemp, Warning, TEXT("Door slam effect not yet implemented"));
            break;
            
        case EHorrorEventType::ObjectFall:
            // TODO: Implement object fall effect
            UE_LOG(LogTemp, Warning, TEXT("Object fall effect not yet implemented"));
            break;
            
        case EHorrorEventType::ShadowMovement:
            // TODO: Implement shadow movement effect
            UE_LOG(LogTemp, Warning, TEXT("Shadow movement effect not yet implemented"));
            break;
            
        case EHorrorEventType::CreatureSound:
            if (CreatureSound && HorrorAudioComponent)
            {
                HorrorAudioComponent->SetSound(CreatureSound);
                HorrorAudioComponent->SetWorldLocation(Location);
                HorrorAudioComponent->Play();
            }
            break;
    }

    OnHorrorEventTriggered(EventType, Location, Intensity);
}

void AHorrorAtmosphereController::ScheduleRandomEvent()
{
    if (CurrentFearLevel < FEAR_CALM_THRESHOLD)
    {
        return; // Don't trigger events when calm
    }

    // Random event type based on fear level
    TArray<EHorrorEventType> PossibleEvents;
    
    if (CurrentFearLevel >= FEAR_UNEASY_THRESHOLD)
    {
        PossibleEvents.Add(EHorrorEventType::LightFlicker);
        PossibleEvents.Add(EHorrorEventType::Whispers);
    }
    
    if (CurrentFearLevel >= FEAR_TERRIFIED_THRESHOLD)
    {
        PossibleEvents.Add(EHorrorEventType::DoorSlam);
        PossibleEvents.Add(EHorrorEventType::ObjectFall);
        PossibleEvents.Add(EHorrorEventType::ShadowMovement);
    }
    
    if (CurrentFearLevel >= FEAR_TERRIFIED_THRESHOLD)
    {
        PossibleEvents.Add(EHorrorEventType::CreatureSound);
    }

    if (PossibleEvents.Num() > 0)
    {
        EHorrorEventType SelectedEvent = PossibleEvents[FMath::RandRange(0, PossibleEvents.Num() - 1)];
        FVector RandomLocation = GetActorLocation() + FVector(
            FMath::RandRange(-1000.0f, 1000.0f),
            FMath::RandRange(-1000.0f, 1000.0f),
            0.0f
        );
        
        TriggerHorrorEvent(SelectedEvent, RandomLocation, CurrentFearLevel);
    }

    LastEventTime = GetWorld()->GetTimeSeconds();
}

void AHorrorAtmosphereController::FlickerLights(float Duration, float Intensity)
{
    UE_LOG(LogTemp, Warning, TEXT("Flickering lights for %.2f seconds"), Duration);

    // Flicker all dynamic lights
    for (APointLight* Light : DynamicHorrorLights)
    {
        if (Light && Light->GetLightComponent())
        {
            ULightComponent* LightComp = Light->GetLightComponent();
            float OriginalIntensity = OriginalPointLightIntensities.Contains(Light) ? 
                OriginalPointLightIntensities[Light] : LightComp->Intensity;
            
            // Create flickering effect - this would be better implemented with a timeline
            float FlickerIntensity = OriginalIntensity * (1.0f - Intensity);
            LightComp->SetIntensity(FlickerIntensity);
            
            // TODO: Use a timer to restore original intensity after Duration
        }
    }
}

void AHorrorAtmosphereController::CreateSupernaturalDarkness(FVector Center, float Radius, float Duration)
{
    UE_LOG(LogTemp, Warning, TEXT("Creating supernatural darkness at %s"), *Center.ToString());
    
    // TODO: Implement localized darkness effect
    // This could involve:
    // - Spawning dark fog particles
    // - Reducing light intensity in radius
    // - Adding supernatural visual effects
}

void AHorrorAtmosphereController::PlayMalayWhispers(FVector Location)
{
    if (WhispersSound && HorrorAudioComponent)
    {
        HorrorAudioComponent->SetSound(WhispersSound);
        HorrorAudioComponent->SetWorldLocation(Location);
        HorrorAudioComponent->Play();
        
        UE_LOG(LogTemp, Warning, TEXT("Playing Malay whispers at location"));
    }
}

void AHorrorAtmosphereController::UpdateAmbientIntensity()
{
    // Adjust ambient lighting based on fear level
    float TargetIntensity = FMath::Lerp(BaseAmbientIntensity, MinAmbientIntensity, CurrentFearLevel);
    
    for (ADirectionalLight* Light : SceneLights)
    {
        if (Light && Light->GetLightComponent())
        {
            Light->GetLightComponent()->SetIntensity(TargetIntensity);
        }
    }
}

void AHorrorAtmosphereController::PlayPrayerCall()
{
    UE_LOG(LogTemp, Warning, TEXT("Prayer call - reducing fear temporarily"));
    
    // Temporarily reduce fear by 20%
    SetFearLevel(CurrentFearLevel * 0.8f);
}

void AHorrorAtmosphereController::ShowProtectiveSymbols(FVector Location)
{
    UE_LOG(LogTemp, Warning, TEXT("Showing protective symbols at %s"), *Location.ToString());
    
    // TODO: Implement protective symbol visualization
    // This could show Islamic calligraphy or traditional Malaysian protective symbols
}

void AHorrorAtmosphereController::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    
    DOREPLIFETIME(AHorrorAtmosphereController, CurrentFearLevel);
}

void AHorrorAtmosphereController::UpdateLightingBasedOnFear()
{
    UpdateAmbientIntensity();
    
    // Additional lighting effects based on fear category
    switch (CurrentFearCategory)
    {
        case EFearLevel::Calm:
            // Normal lighting
            break;
            
        case EFearLevel::Uneasy:
            // Slight dimming, occasional flickers
            if (FMath::RandRange(0.0f, 1.0f) < 0.1f) // 10% chance
            {
                FlickerLights(1.0f, 0.3f);
            }
            break;
            
        case EFearLevel::Terrified:
            // More aggressive lighting changes
            if (FMath::RandRange(0.0f, 1.0f) < 0.3f) // 30% chance
            {
                FlickerLights(2.0f, 0.6f);
            }
            break;
            
        case EFearLevel::Panic:
            // Extreme lighting disturbances
            if (FMath::RandRange(0.0f, 1.0f) < 0.5f) // 50% chance
            {
                FlickerLights(3.0f, 0.8f);
            }
            break;
    }
}

void AHorrorAtmosphereController::UpdateAudioBasedOnFear()
{
    if (!HorrorAudioComponent) return;

    switch (CurrentFearCategory)
    {
        case EFearLevel::Calm:
            // Only ambient sounds
            if (HorrorAudioComponent->IsPlaying())
            {
                HorrorAudioComponent->Stop();
            }
            break;
            
        case EFearLevel::Uneasy:
            // Add tension music
            if (TensionMusic && !HorrorAudioComponent->IsPlaying())
            {
                HorrorAudioComponent->SetSound(TensionMusic);
                HorrorAudioComponent->SetVolumeMultiplier(0.3f);
                HorrorAudioComponent->Play();
            }
            break;
            
        case EFearLevel::Terrified:
            // Increase tension volume
            if (HorrorAudioComponent->IsPlaying())
            {
                HorrorAudioComponent->SetVolumeMultiplier(0.6f);
            }
            break;
            
        case EFearLevel::Panic:
            // Maximum audio intensity
            if (HorrorAudioComponent->IsPlaying())
            {
                HorrorAudioComponent->SetVolumeMultiplier(1.0f);
            }
            break;
    }
}

EFearLevel AHorrorAtmosphereController::CalculateFearCategory(float FearLevel) const
{
    if (FearLevel <= FEAR_CALM_THRESHOLD)
        return EFearLevel::Calm;
    else if (FearLevel <= FEAR_UNEASY_THRESHOLD)
        return EFearLevel::Uneasy;
    else if (FearLevel <= FEAR_TERRIFIED_THRESHOLD)
        return EFearLevel::Terrified;
    else
        return EFearLevel::Panic;
}