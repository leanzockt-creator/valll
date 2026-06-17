#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "Gameplay/FPGameState.h"
#include "FPPlayerState.generated.h"

UCLASS()
class FRACTUREPROTOCOL_API AFPPlayerState : public APlayerState
{
    GENERATED_BODY()

public:
    AFPPlayerState();

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    UFUNCTION(BlueprintPure, Category = "Economy")
    int32 GetCredits() const { return Credits; }

    UFUNCTION(BlueprintPure, Category = "Stats")
    int32 GetKills() const { return Kills; }

    UFUNCTION(BlueprintPure, Category = "Stats")
    int32 GetDeaths() const { return Deaths; }

    UFUNCTION(BlueprintPure, Category = "Stats")
    int32 GetAssists() const { return Assists; }

    UFUNCTION(BlueprintPure, Category = "Team")
    EFPTeamSide GetTeamSide() const { return TeamSide; }

    void ServerApplyCreditsDelta(int32 Delta, int32 MinCredits = 0, int32 MaxCredits = 12000);
    void ServerRegisterKill();
    void ServerRegisterDeath();
    void ServerRegisterAssist();
    void ServerSetTeamSide(EFPTeamSide InTeamSide);

protected:
    UPROPERTY(ReplicatedUsing = OnRep_Credits, BlueprintReadOnly, Category = "Economy")
    int32 Credits = 800;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Stats")
    int32 Kills = 0;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Stats")
    int32 Deaths = 0;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Stats")
    int32 Assists = 0;

    UPROPERTY(Replicated, BlueprintReadOnly, Category = "Team")
    EFPTeamSide TeamSide = EFPTeamSide::Attackers;

    UFUNCTION()
    void OnRep_Credits();

    UFUNCTION(BlueprintImplementableEvent, Category = "Economy")
    void BP_OnCreditsChanged(int32 NewCredits);
};
