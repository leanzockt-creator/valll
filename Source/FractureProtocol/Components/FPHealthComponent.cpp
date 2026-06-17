#include "Components/FPHealthComponent.h"

#include "Net/UnrealNetwork.h"

UFPHealthComponent::UFPHealthComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
    SetIsReplicatedByDefault(true);
}

void UFPHealthComponent::GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(UFPHealthComponent, Health);
}

void UFPHealthComponent::ServerApplyValidatedDamage(float Damage, AController* InstigatorController, AActor* DamageCauser)
{
    if (!GetOwner() || !GetOwner()->HasAuthority())
    {
        return;
    }

    if (Damage <= 0.0f || Health <= 0.0f)
    {
        return;
    }

    const float PreviousHealth = Health;
    Health = FMath::Max(0.0f, Health - Damage);

    OnHealthChanged.Broadcast(this, Health, MaxHealth);

    if (Health <= 0.0f && PreviousHealth > 0.0f)
    {
        OnOwnerKilled.Broadcast(GetOwner());
    }
}

void UFPHealthComponent::OnRep_Health(float PreviousHealth)
{
    OnHealthChanged.Broadcast(this, Health, MaxHealth);
}
