#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Gameplay/FPGameState.h"
#include "FPGameMode.generated.h"

class AFPPlayerState;
class APlayerController;

UCLASS()
class FRACTUREPROTOCOL_API AFPGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    AFPGameMode();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void PostLogin(APlayerController* NewPlayer) override;

    UFUNCTION(BlueprintCallable, Category = "Round")
    void ForceAdvanceRoundPhase();

protected:
    void StartBuyPhase();
    void StartActionPhase();
    void StartPostRoundPhase();
    void StartNextRound();
    void HandleHalftimeSwapIfNeeded();
    void ApplyEndRoundEconomy(EFPTeamSide WinningSide);

    float GetCurrentPhaseDuration() const;
    void PushRoundStateToGameState();

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Round")
    float BuyPhaseDuration = 25.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Round")
    float ActionPhaseDuration = 110.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Round")
    float PostRoundDuration = 10.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Round")
    int32 RoundsPerHalf = 12;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Round")
    int32 MaxRegulationRounds = 24;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Round")
    int32 OvertimeRoundBlock = 2;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Economy")
    int32 WinReward = 3000;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Economy")
    int32 LossReward = 1900;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Economy")
    int32 PlantReward = 300;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Economy")
    int32 DefuseReward = 400;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Round")
    int32 RoundIndex = 1;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Round")
    EFPRoundPhase RoundPhase = EFPRoundPhase::Buy;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Round")
    EFPTeamSide AttackSide = EFPTeamSide::Attackers;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Round")
    float PhaseTimeRemaining = 0.0f;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Teams")
    int32 TeamAAssignedCount = 0;
};
