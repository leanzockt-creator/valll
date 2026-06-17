#include "Characters/FPCharacter.h"

#include "Components/FPCombatComponent.h"
#include "Components/FPHealthComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Net/UnrealNetwork.h"
#include "Networking/FPLagCompensationComponent.h"

AFPCharacter::AFPCharacter()
{
    PrimaryActorTick.bCanEverTick = true;
    bReplicates = true;
    SetReplicateMovement(true);

    HealthComponent = CreateDefaultSubobject<UFPHealthComponent>(TEXT("HealthComponent"));
    CombatComponent = CreateDefaultSubobject<UFPCombatComponent>(TEXT("CombatComponent"));
    LagCompensationComponent = CreateDefaultSubobject<UFPLagCompensationComponent>(TEXT("LagCompensationComponent"));

    GetCharacterMovement()->AirControl = 0.2f;
    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void AFPCharacter::BeginPlay()
{
    Super::BeginPlay();
    RefreshReplicatedMovementStance();
}

void AFPCharacter::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);

    if (HasAuthority())
    {
        RefreshReplicatedMovementStance();
    }
}

void AFPCharacter::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);
    DOREPLIFETIME(AFPCharacter, ReplicatedStance);
}

void AFPCharacter::SetWantsToRun(bool bInWantsToRun)
{
    bWantsToRun = bInWantsToRun;
    RefreshMovementSpeed();

    if (!HasAuthority())
    {
        ServerSetWantsToRun(bInWantsToRun);
    }
}

void AFPCharacter::ServerSetWantsToRun_Implementation(bool bInWantsToRun)
{
    bWantsToRun = bInWantsToRun;
    RefreshMovementSpeed();
}

void AFPCharacter::RefreshMovementSpeed()
{
    if (GetCharacterMovement()->IsCrouching())
    {
        GetCharacterMovement()->MaxWalkSpeed = CrouchSpeed;
        return;
    }

    GetCharacterMovement()->MaxWalkSpeed = bWantsToRun ? RunSpeed : WalkSpeed;
}

void AFPCharacter::RefreshReplicatedMovementStance()
{
    EFPMovementStance NewStance = EFPMovementStance::Walking;

    if (GetCharacterMovement()->IsFalling())
    {
        NewStance = EFPMovementStance::Airborne;
    }
    else if (GetCharacterMovement()->IsCrouching())
    {
        NewStance = EFPMovementStance::Crouching;
    }
    else if (bWantsToRun)
    {
        NewStance = EFPMovementStance::Running;
    }

    if (ReplicatedStance != NewStance)
    {
        ReplicatedStance = NewStance;
        OnRep_MovementStance();
    }
}

void AFPCharacter::OnRep_MovementStance()
{
    BP_OnMovementStanceChanged(ReplicatedStance);
}
