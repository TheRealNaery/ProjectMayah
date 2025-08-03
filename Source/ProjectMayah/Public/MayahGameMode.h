#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "MayahGameMode.generated.h"

UCLASS()
class PROJECTMAYAH_API AMayahGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AMayahGameMode();

    // Player management
    virtual void PostLogin(APlayerController* NewPlayer) override;
    virtual void Logout(AController* Exiting) override;

    // Episode management
    UFUNCTION(BlueprintCallable, Category = "Mayah|Multiplayer")
    void StartEpisode(int32 EpisodeNumber);

    UFUNCTION(BlueprintCallable, Category = "Mayah|Multiplayer")
    void CompleteEpisode(bool bSuccess);

    // Fear level management
    UFUNCTION(BlueprintCallable, Category = "Mayah|Horror")
    void UpdateGlobalFearLevel(float NewFearLevel);

    UFUNCTION(BlueprintPure, Category = "Mayah|Horror")
    float GetGlobalFearLevel() const { return GlobalFearLevel; }

    // Player count and settings
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mayah|Multiplayer")
    int32 MaxPlayers = 4;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mayah|Multiplayer")
    float PlayerRespawnDelay = 5.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Mayah|Horror")
    float BaseFearLevel = 0.2f;

protected:
    virtual void BeginPlay() override;

    // Current episode state
    UPROPERTY(BlueprintReadOnly, Category = "Mayah|Episode")
    int32 CurrentEpisode = 1;

    UPROPERTY(BlueprintReadOnly, Category = "Mayah|Episode")
    bool bEpisodeInProgress = false;

    // Fear management
    UPROPERTY(BlueprintReadOnly, Replicated, Category = "Mayah|Horror")
    float GlobalFearLevel = 0.2f;

    // Connected players tracking
    UPROPERTY(BlueprintReadOnly, Category = "Mayah|Multiplayer")
    TArray<APlayerController*> ConnectedPlayers;

    // Episode objectives
    UFUNCTION(BlueprintImplementableEvent, Category = "Mayah|Episode")
    void OnEpisodeStarted(int32 EpisodeNumber);

    UFUNCTION(BlueprintImplementableEvent, Category = "Mayah|Episode")
    void OnEpisodeCompleted(bool bSuccess);

    // Network replication
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

private:
    // Internal tracking
    int32 PlayersAlive = 0;
    float LastFearUpdate = 0.0f;
    
    // Lighting management
    void ApplyLightingFixes();
};