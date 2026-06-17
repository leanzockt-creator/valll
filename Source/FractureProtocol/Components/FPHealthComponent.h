#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "FPHealthComponent.generated.h"

class AController;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_ThreeParams(FFPOnHealthChanged, UFPHealthComponent*, HealthComponent, float, NewHealth, float, MaxHealth);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FFPOnOwnerKilled, AActor*, Victim);

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class FRACTUREPROTOCOL_API UFPHealthComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UFPHealthComponent();

    virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;

    UFUNCTION(BlueprintCallable, Category = "Health")
    void ServerApplyValidatedDamage(float Damage, AController* InstigatorController, AActor* DamageCauser);

    UFUNCTION(BlueprintPure, Category = "Health")
    float GetHealth() const { return Health; }

    UFUNCTION(BlueprintPure, Category = "Health")
    float GetMaxHealth() const { return MaxHealth; }

    UPROPERTY(BlueprintAssignable, Category = "Health")
    FFPOnHealthChanged OnHealthChanged;

    UPROPERTY(BlueprintAssignable, Category = "Health")
    FFPOnOwnerKilled OnOwnerKilled;

protected:
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Health")
    float MaxHealth = 100.0f;

    UPROPERTY(ReplicatedUsing = OnRep_Health, BlueprintReadOnly, Category = "Health")
    float Health = 100.0f;

    UFUNCTION()
    void OnRep_Health(float PreviousHealth);
};
