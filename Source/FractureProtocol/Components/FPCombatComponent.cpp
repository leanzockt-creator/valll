#include "Components/FPCombatComponent.h"

#include "Components/FPHealthComponent.h"
#include "GameFramework/Actor.h"
#include "Networking/FPLagCompensationComponent.h"

UFPCombatComponent::UFPCombatComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
    SetIsReplicatedByDefault(true);
}

void UFPCombatComponent::LocalPredictedFire(
    const FVector_NetQuantize& Origin,
    const FVector_NetQuantizeNormal& Direction,
    float ClientShotTimestamp)
{
    BP_PlayLocalPredictedFireFX(Origin, Direction);
    ServerFire(Origin, Direction, ClientShotTimestamp);
}

void UFPCombatComponent::ServerFire_Implementation(
    const FVector_NetQuantize& Origin,
    const FVector_NetQuantizeNormal& Direction,
    float ClientShotTimestamp)
{
    FHitResult Hit;
    const bool bHitApplied = ValidateAndApplyHit(Origin, Direction, ClientShotTimestamp, Hit);
    MulticastPlayFireFX(Origin, Direction);

    if (bHitApplied)
    {
        if (AActor* HitActor = Hit.GetActor())
        {
            UE_LOG(LogTemp, Verbose, TEXT("Server validated hit on %s"), *HitActor->GetName());
        }
    }
}

void UFPCombatComponent::MulticastPlayFireFX_Implementation(
    const FVector_NetQuantize& Origin,
    const FVector_NetQuantizeNormal& Direction)
{
    // Intentionally lightweight at foundation stage; Niagara and sound cues bind in Blueprint.
}

bool UFPCombatComponent::ValidateAndApplyHit(
    const FVector& Origin,
    const FVector& Direction,
    float ClientShotTimestamp,
    FHitResult& OutHit) const
{
    AActor* OwnerActor = GetOwner();
    if (!OwnerActor || !OwnerActor->HasAuthority())
    {
        return false;
    }

    const FVector TraceEnd = Origin + (Direction * WeaponFireConfig.MaxRange);
    FCollisionQueryParams TraceParams(SCENE_QUERY_STAT(ServerFireTrace), false, OwnerActor);

    const bool bBlockingHit = GetWorld()->LineTraceSingleByChannel(
        OutHit,
        Origin,
        TraceEnd,
        ECC_Visibility,
        TraceParams);

    if (!bBlockingHit)
    {
        return false;
    }

    AActor* HitActor = OutHit.GetActor();
    if (!HitActor)
    {
        return false;
    }

    UFPLagCompensationComponent* LagComp = HitActor->FindComponentByClass<UFPLagCompensationComponent>();
    if (LagComp)
    {
        FVector RewoundLocation;
        if (!LagComp->RewindToTimestamp(ClientShotTimestamp, RewoundLocation))
        {
            return false;
        }
    }

    UFPHealthComponent* HealthComponent = HitActor->FindComponentByClass<UFPHealthComponent>();
    if (!HealthComponent)
    {
        return false;
    }

    const bool bIsHeadshot = OutHit.BoneName == FName("head");
    const float AppliedDamage = bIsHeadshot
        ? WeaponFireConfig.BaseDamage * WeaponFireConfig.HeadshotMultiplier
        : WeaponFireConfig.BaseDamage;

    HealthComponent->ServerApplyValidatedDamage(AppliedDamage, nullptr, OwnerActor);
    return true;
}
