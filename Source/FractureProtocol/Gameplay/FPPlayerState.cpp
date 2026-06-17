#include "Gameplay/FPPlayerState.h"

#include "Net/UnrealNetwork.h"

AFPPlayerState::AFPPlayerState()
{
    bReplicates = true;
}

void AFPPlayerState::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(AFPPlayerState, Credits);
    DOREPLIFETIME(AFPPlayerState, Kills);
    DOREPLIFETIME(AFPPlayerState, Deaths);
    DOREPLIFETIME(AFPPlayerState, Assists);
    DOREPLIFETIME(AFPPlayerState, TeamSide);
}

void AFPPlayerState::ServerApplyCreditsDelta(int32 Delta, int32 MinCredits, int32 MaxCredits)
{
    Credits = FMath::Clamp(Credits + Delta, MinCredits, MaxCredits);
    OnRep_Credits();
}

void AFPPlayerState::ServerRegisterKill()
{
    ++Kills;
}

void AFPPlayerState::ServerRegisterDeath()
{
    ++Deaths;
}

void AFPPlayerState::ServerRegisterAssist()
{
    ++Assists;
}

void AFPPlayerState::ServerSetTeamSide(EFPTeamSide InTeamSide)
{
    TeamSide = InTeamSide;
}

void AFPPlayerState::OnRep_Credits()
{
    BP_OnCreditsChanged(Credits);
}
