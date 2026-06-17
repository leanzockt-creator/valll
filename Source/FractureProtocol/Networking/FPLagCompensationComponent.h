#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FPLagCompensationComponent.generated.h"

USTRUCT(BlueprintType)
struct FFPLagSnapshot
{
    GENERATED_BODY()

    UPROPERTY()
    float ServerWorldTimeSeconds = 0.0f;

    UPROPERTY()
    FVector_NetQuantize10 Location = FVector::ZeroVector;
};

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class FRACTUREPROTOCOL_API UFPLagCompensationComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UFPLagCompensationComponent();

    virtual void BeginPlay() override;
    virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

    UFUNCTION(BlueprintCallable, Category = "LagComp")
    bool RewindToTimestamp(float ShotServerTime, FVector& OutRewoundLocation) const;

protected:
    UPROPERTY(EditDefaultsOnly, Category = "LagComp")
    float SnapshotHistorySeconds = 0.35f;

    UPROPERTY()
    TArray<FFPLagSnapshot> SnapshotHistory;
};
