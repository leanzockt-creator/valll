#include "Gameplay/FPGameMode.h"

#include "EngineUtils.h"
#include "Gameplay/FPGameState.h"
#include "Gameplay/FPPlayerState.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/PlayerState.h"

AFPGameMode::AFPGameMode()
{
    PrimaryActorTick.bCanEverTick = true;

    GameStateClass = AFPGameState::StaticClass();
    PlayerStateClass = AFPPlayerState::StaticClass();
}

void AFPGameMode::BeginPlay()
{
    Super::BeginPlay();
    StartBuyPhase();
}

void AFPGameMode::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    if (!HasAuthority())
    {
        return;
    }

    PhaseTimeRemaining = FMath::Max(0.0f, PhaseTimeRemaining - DeltaSeconds);
    PushRoundStateToGameState();

    if (PhaseTimeRemaining <= KINDA_SMALL_NUMBER)
    {
        ForceAdvanceRoundPhase();
    }
}

void AFPGameMode::PostLogin(APlayerController* NewPlayer)
{
    Super::PostLogin(NewPlayer);

    if (!HasAuthority() || !NewPlayer)
    {
        return;
    }

    AFPPlayerState* FPPlayerState = NewPlayer->GetPlayerState<AFPPlayerState>();
    if (!FPPlayerState)
    {
        return;
    }

    const EFPTeamSide AssignedSide = (TeamAAssignedCount % 2 == 0) ? EFPTeamSide::Attackers : EFPTeamSide::Defenders;
    FPPlayerState->ServerSetTeamSide(AssignedSide);
    ++TeamAAssignedCount;
}

void AFPGameMode::ForceAdvanceRoundPhase()
{
    if (!HasAuthority())
    {
        return;
    }

    switch (RoundPhase)
    {
    case EFPRoundPhase::Buy:
        StartActionPhase();
        break;
    case EFPRoundPhase::Action:
        ApplyEndRoundEconomy(EFPTeamSide::Attackers);
        StartPostRoundPhase();
        break;
    case EFPRoundPhase::PostRound:
        StartNextRound();
        break;
    default:
        break;
    }
}

void AFPGameMode::StartBuyPhase()
{
    RoundPhase = EFPRoundPhase::Buy;
    PhaseTimeRemaining = BuyPhaseDuration;
    PushRoundStateToGameState();
}

void AFPGameMode::StartActionPhase()
{
    RoundPhase = EFPRoundPhase::Action;
    PhaseTimeRemaining = ActionPhaseDuration;
    PushRoundStateToGameState();
}

void AFPGameMode::StartPostRoundPhase()
{
    RoundPhase = EFPRoundPhase::PostRound;
    PhaseTimeRemaining = PostRoundDuration;
    PushRoundStateToGameState();
}

void AFPGameMode::StartNextRound()
{
    ++RoundIndex;
    HandleHalftimeSwapIfNeeded();
    StartBuyPhase();
}

void AFPGameMode::HandleHalftimeSwapIfNeeded()
{
    if (RoundIndex == (RoundsPerHalf + 1))
    {
        AttackSide = (AttackSide == EFPTeamSide::Attackers) ? EFPTeamSide::Defenders : EFPTeamSide::Attackers;
    }

    if (RoundIndex > MaxRegulationRounds && ((RoundIndex - MaxRegulationRounds) % OvertimeRoundBlock == 1))
    {
        AttackSide = (AttackSide == EFPTeamSide::Attackers) ? EFPTeamSide::Defenders : EFPTeamSide::Attackers;
    }
}

void AFPGameMode::ApplyEndRoundEconomy(EFPTeamSide WinningSide)
{
    for (TActorIterator<APlayerState> It(GetWorld()); It; ++It)
    {
        AFPPlayerState* FPPlayerState = Cast<AFPPlayerState>(*It);
        if (!FPPlayerState)
        {
            continue;
        }

        const int32 Reward = (FPPlayerState->GetTeamSide() == WinningSide) ? WinReward : LossReward;
        FPPlayerState->ServerApplyCreditsDelta(Reward);
    }
}

float AFPGameMode::GetCurrentPhaseDuration() const
{
    switch (RoundPhase)
    {
    case EFPRoundPhase::Buy:
        return BuyPhaseDuration;
    case EFPRoundPhase::Action:
        return ActionPhaseDuration;
    case EFPRoundPhase::PostRound:
        return PostRoundDuration;
    default:
        return 0.0f;
    }
}

void AFPGameMode::PushRoundStateToGameState()
{
    AFPGameState* FPGameState = GetGameState<AFPGameState>();
    if (!FPGameState)
    {
        return;
    }

    FPGameState->ServerSetRoundState(RoundIndex, RoundPhase, PhaseTimeRemaining, AttackSide);
}
