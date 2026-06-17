#include "Gameplay/FPGameState.h"

#include "Net/UnrealNetwork.h"

AFPGameState::AFPGameState()
{
    bReplicates = true;
}

void AFPGameState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(AFPGameState, RoundIndex);
    DOREPLIFETIME(AFPGameState, RoundPhase);
    DOREPLIFETIME(AFPGameState, PhaseTimeRemaining);
    DOREPLIFETIME(AFPGameState, AttackSide);
}

void AFPGameState::ServerSetRoundState(
    int32 InRoundIndex,
    EFPRoundPhase InRoundPhase,
    float InPhaseTimeRemaining,
    EFPTeamSide InAttackSide)
{
    RoundIndex = InRoundIndex;
    RoundPhase = InRoundPhase;
    PhaseTimeRemaining = InPhaseTimeRemaining;
    AttackSide = InAttackSide;

    OnRep_RoundState();
}

void AFPGameState::OnRep_RoundState()
{
    BP_OnRoundStateUpdated();
}
