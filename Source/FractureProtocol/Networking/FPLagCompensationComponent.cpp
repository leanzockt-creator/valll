#include "Networking/FPLagCompensationComponent.h"

#include "GameFramework/Actor.h"

UFPLagCompensationComponent::UFPLagCompensationComponent()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void UFPLagCompensationComponent::BeginPlay()
{
    Super::BeginPlay();
}

void UFPLagCompensationComponent::TickComponent(
    float DeltaTime,
    ELevelTick TickType,
    FActorComponentTickFunction* ThisTickFunction)
{
    Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

    AActor* OwnerActor = GetOwner();
    if (!OwnerActor || !OwnerActor->HasAuthority())
    {
        return;
    }

    FFPLagSnapshot Snapshot;
    Snapshot.ServerWorldTimeSeconds = GetWorld()->GetTimeSeconds();
    Snapshot.Location = OwnerActor->GetActorLocation();
    SnapshotHistory.Add(Snapshot);

    const float OldestAllowedTime = Snapshot.ServerWorldTimeSeconds - SnapshotHistorySeconds;
    SnapshotHistory.RemoveAll([OldestAllowedTime](const FFPLagSnapshot& InSnapshot)
    {
        return InSnapshot.ServerWorldTimeSeconds < OldestAllowedTime;
    });
}

bool UFPLagCompensationComponent::RewindToTimestamp(float ShotServerTime, FVector& OutRewoundLocation) const
{
    if (SnapshotHistory.IsEmpty())
    {
        return false;
    }

    const FFPLagSnapshot* BestSnapshot = nullptr;
    float BestDelta = TNumericLimits<float>::Max();

    for (const FFPLagSnapshot& Snapshot : SnapshotHistory)
    {
        const float Delta = FMath::Abs(Snapshot.ServerWorldTimeSeconds - ShotServerTime);
        if (Delta < BestDelta)
        {
            BestDelta = Delta;
            BestSnapshot = &Snapshot;
        }
    }

    if (!BestSnapshot)
    {
        return false;
    }

    OutRewoundLocation = BestSnapshot->Location;
    return true;
}
