#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "FPCharacter.generated.h"

class UFPCombatComponent;
class UFPHealthComponent;
class UFPLagCompensationComponent;

UENUM(BlueprintType)
enum class EFPMovementStance : uint8
{
    Walking,
    Running,
    Crouching,
    Airborne
};

UCLASS()
class FRACTUREPROTOCOL_API AFPCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AFPCharacter();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaSeconds) override;
    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    UFUNCTION(BlueprintCallable, Category = "Movement")
    void SetWantsToRun(bool bInWantsToRun);

    UFUNCTION(BlueprintPure, Category = "Movement")
    EFPMovementStance GetReplicatedStance() const { return ReplicatedStance; }

protected:
    UFUNCTION(Server, Reliable)
    void ServerSetWantsToRun(bool bInWantsToRun);

    void RefreshMovementSpeed();
    void RefreshReplicatedMovementStance();

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    TObjectPtr<UFPHealthComponent> HealthComponent;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    TObjectPtr<UFPCombatComponent> CombatComponent;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
    TObjectPtr<UFPLagCompensationComponent> LagCompensationComponent;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
    float WalkSpeed = 300.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
    float RunSpeed = 560.0f;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Movement")
    float CrouchSpeed = 220.0f;

    UPROPERTY(ReplicatedUsing = OnRep_MovementStance, BlueprintReadOnly, Category = "Movement")
    EFPMovementStance ReplicatedStance = EFPMovementStance::Walking;

    UPROPERTY()
    bool bWantsToRun = false;

    UFUNCTION()
    void OnRep_MovementStance();

    UFUNCTION(BlueprintImplementableEvent, Category = "Movement")
    void BP_OnMovementStanceChanged(EFPMovementStance NewStance);
};
