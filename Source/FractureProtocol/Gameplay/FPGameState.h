#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "FPGameState.generated.h"

UENUM(BlueprintType)
enum class EFPTeamSide : uint8
{
    Attackers,
    Defenders
};

UENUM(BlueprintType)
enum class EFPRoundPhase : uint8
{
    Buy,
    Action,
    PostRound
};

UCLASS()
class FRACTUREPROTOCOL_API AFPGameState : public AGameStateBase
{
    GENERATED_BODY()

public:
    AFPGameState();

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    UFUNCTION(BlueprintPure, Category = "Round")
    int32 GetRoundIndex() const { return RoundIndex; }

    UFUNCTION(BlueprintPure, Category = "Round")
    EFPRoundPhase GetRoundPhase() const { return RoundPhase; }

    UFUNCTION(BlueprintPure, Category = "Round")
    float GetPhaseTimeRemaining() const { return PhaseTimeRemaining; }

    UFUNCTION(BlueprintPure, Category = "Round")
    EFPTeamSide GetAttackSide() const { return AttackSide; }

    void ServerSetRoundState(int32 InRoundIndex, EFPRoundPhase InRoundPhase, float InPhaseTimeRemaining, EFPTeamSide InAttackSide);

protected:
    UPROPERTY(ReplicatedUsing = OnRep_RoundState, BlueprintReadOnly, Category = "Round")
    int32 RoundIndex = 1;

    UPROPERTY(ReplicatedUsing = OnRep_RoundState, BlueprintReadOnly, Category = "Round")
    EFPRoundPhase RoundPhase = EFPRoundPhase::Buy;

    UPROPERTY(ReplicatedUsing = OnRep_RoundState, BlueprintReadOnly, Category = "Round")
    float PhaseTimeRemaining = 0.0f;

    UPROPERTY(ReplicatedUsing = OnRep_RoundState, BlueprintReadOnly, Category = "Round")
    EFPTeamSide AttackSide = EFPTeamSide::Attackers;

    UFUNCTION()
    void OnRep_RoundState();

    UFUNCTION(BlueprintImplementableEvent, Category = "Round")
    void BP_OnRoundStateUpdated();
};
