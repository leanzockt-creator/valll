#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FPCombatComponent.generated.h"

class UCameraComponent;

USTRUCT(BlueprintType)
struct FFPWeaponFireConfig
{
    GENERATED_BODY()

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
    float BaseDamage = 32.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
    float HeadshotMultiplier = 2.5f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
    float MaxRange = 25000.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
    float ArmorPenetration = 0.25f;
};

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class FRACTUREPROTOCOL_API UFPCombatComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UFPCombatComponent();

    UFUNCTION(BlueprintCallable, Category = "Combat")
    void LocalPredictedFire(const FVector_NetQuantize& Origin, const FVector_NetQuantizeNormal& Direction, float ClientShotTimestamp);

    UFUNCTION(BlueprintPure, Category = "Combat")
    const FFPWeaponFireConfig& GetWeaponFireConfig() const { return WeaponFireConfig; }

protected:
    UFUNCTION(BlueprintImplementableEvent, Category = "Combat")
    void BP_PlayLocalPredictedFireFX(const FVector& Origin, const FVector& Direction);

    UFUNCTION(Server, Reliable)
    void ServerFire(const FVector_NetQuantize& Origin, const FVector_NetQuantizeNormal& Direction, float ClientShotTimestamp);

    UFUNCTION(NetMulticast, Unreliable)
    void MulticastPlayFireFX(const FVector_NetQuantize& Origin, const FVector_NetQuantizeNormal& Direction);

    bool ValidateAndApplyHit(
        const FVector& Origin,
        const FVector& Direction,
        float ClientShotTimestamp,
        FHitResult& OutHit) const;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Combat")
    FFPWeaponFireConfig WeaponFireConfig;
};
