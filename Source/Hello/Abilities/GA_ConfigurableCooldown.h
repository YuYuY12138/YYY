#pragma once

#include "Abilities/GameplayAbility.h"
#include "GA_ConfigurableCooldown.generated.h"

class UGameplayEffect;

/**
 * Gameplay ability that applies a configurable cooldown effect using a SetByCaller duration.
 */
UCLASS(Blueprintable)
class UGA_ConfigurableCooldown : public UGameplayAbility
{
    GENERATED_BODY()

public:
    UGA_ConfigurableCooldown();

    virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

protected:
    /**
     * Cooldown Gameplay Effect that expects a SetByCaller duration value.
     */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Cooldown")
    TSubclassOf<UGameplayEffect> CooldownEffect;

    /**
     * SetByCaller name used to push the cooldown duration into the GameplayEffect spec.
     */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Cooldown")
    FName CooldownSetByCallerName;

    /**
     * Base cooldown duration that can be authored as a scalable float or via data tables.
     */
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Cooldown")
    FScalableFloat DefaultCooldown;

    /**
     * Blueprint event that allows child abilities to implement their logic after the cooldown is applied and the ability is committed.
     */
    UFUNCTION(BlueprintImplementableEvent, Category = "Ability")
    void OnAbilityLogicExecuted(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo& ActorInfo, const FGameplayAbilityActivationInfo& ActivationInfo, const FGameplayEventData* TriggerEventData);

    /**
     * Calculates the cooldown duration, preferring event supplied magnitude when available.
     */
    UFUNCTION(BlueprintCallable, Category = "Cooldown")
    float ResolveCooldownDuration(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayEventData* TriggerEventData) const;

    /**
     * Applies the configurable cooldown GameplayEffect to the owner.
     */
    UFUNCTION(BlueprintCallable, Category = "Cooldown")
    void ApplyConfigurableCooldown(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) const;

    virtual bool ApplyCooldown(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) const override;
};
