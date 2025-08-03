#include "MayahGameMode.h"
#include "Engine/World.h"
#include "Net/UnrealNetwork.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

AMayahGameMode::AMayahGameMode()
{
    // Set default pawn class to your first person character
    // DefaultPawnClass = AFPSCharacter::StaticClass(); // We'll create this later
    
    // Set this to be replicated
    bReplicates = true;
    bAlwaysRelevant = true;
    
    // Initialize values
    GlobalFearLevel = BaseFearLevel;
    CurrentEpisode = 1;
    bEpisodeInProgress = false;
}

void AMayahGameMode::BeginPlay()
{
    Super::BeginPlay();
    
    UE_LOG(LogTemp, Warning, TEXT("Mayah Game Mode Started - Episode 1: The Pontianak's Cry"));
    
    // Apply lighting fixes for better visibility
    ApplyLightingFixes();
}

void AMayahGameMode::ApplyLightingFixes()
{
    if (GEngine && GEngine->GameViewport)
    {
        // Apply console commands for better lighting
        GEngine->Exec(GetWorld(), TEXT("r.DefaultFeature.AutoExposure 0"));
        GEngine->Exec(GetWorld(), TEXT("r.Exposure.Bias 5.0"));
        GEngine->Exec(GetWorld(), TEXT("r.EyeAdaptation.MinBrightness 0.1"));
        GEngine->Exec(GetWorld(), TEXT("r.EyeAdaptation.MaxBrightness 10.0"));
        GEngine->Exec(GetWorld(), TEXT("r.Lumen.GlobalIllumination.SkyLightLeaking 1"));
        GEngine->Exec(GetWorld(), TEXT("r.SkyLight.RealTimeReflectionCapture 1"));
        
        UE_LOG(LogTemp, Warning, TEXT("Applied lighting fixes for better visibility"));
    }
}

void AMayahGameMode::PostLogin(APlayerController* NewPlayer)
{
    Super::PostLogin(NewPlayer);
    
    if (NewPlayer)
    {
        ConnectedPlayers.AddUnique(NewPlayer);
        PlayersAlive++;
        
        UE_LOG(LogTemp, Warning, TEXT("Player joined: %d/%d players connected"), 
            ConnectedPlayers.Num(), MaxPlayers);
        
        // If this is the first player or we have enough players, consider starting
        if (ConnectedPlayers.Num() == 1 || ConnectedPlayers.Num() >= 2)
        {
            // Auto-start Episode 1 for testing
            if (!bEpisodeInProgress)
            {
                StartEpisode(1);
            }
        }
    }
}

void AMayahGameMode::Logout(AController* Exiting)
{
    if (APlayerController* PC = Cast<APlayerController>(Exiting))
    {
        ConnectedPlayers.Remove(PC);
        PlayersAlive = FMath::Max(0, PlayersAlive - 1);
        
        UE_LOG(LogTemp, Warning, TEXT("Player left: %d/%d players remaining"), 
            ConnectedPlayers.Num(), MaxPlayers);
    }
    
    Super::Logout(Exiting);
}

void AMayahGameMode::StartEpisode(int32 EpisodeNumber)
{
    if (bEpisodeInProgress)
    {
        UE_LOG(LogTemp, Warning, TEXT("Episode already in progress"));
        return;
    }
    
    CurrentEpisode = EpisodeNumber;
    bEpisodeInProgress = true;
    GlobalFearLevel = BaseFearLevel;
    
    UE_LOG(LogTemp, Warning, TEXT("Starting Episode %d with %d players"), 
        EpisodeNumber, ConnectedPlayers.Num());
    
    // Broadcast to blueprint
    OnEpisodeStarted(EpisodeNumber);
}

void AMayahGameMode::CompleteEpisode(bool bSuccess)
{
    if (!bEpisodeInProgress)
    {
        return;
    }
    
    bEpisodeInProgress = false;
    
    UE_LOG(LogTemp, Warning, TEXT("Episode %d completed: %s"), 
        CurrentEpisode, bSuccess ? TEXT("Success") : TEXT("Failed"));
    
    // Reset fear level
    GlobalFearLevel = BaseFearLevel;
    
    // Broadcast to blueprint
    OnEpisodeCompleted(bSuccess);
}

void AMayahGameMode::UpdateGlobalFearLevel(float NewFearLevel)
{
    // Clamp fear level between 0 and 1
    GlobalFearLevel = FMath::Clamp(NewFearLevel, 0.0f, 1.0f);
    
    UE_LOG(LogTemp, Log, TEXT("Global Fear Level: %.2f"), GlobalFearLevel);
}

void AMayahGameMode::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    
    DOREPLIFETIME(AMayahGameMode, GlobalFearLevel);
}