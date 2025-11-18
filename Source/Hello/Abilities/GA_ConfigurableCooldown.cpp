#include "GA_ConfigurableCooldown.h"

#include "AbilitySystemComponent.h"
#include "GameplayEffect.h"
#include "GameplayEffectExtension.h"
#include "Math/UnrealMathUtility.h"

UGA_ConfigurableCooldown::UGA_ConfigurableCooldown()
{
    CooldownSetByCallerName = TEXT("Data.Cooldown");
}

void UGA_ConfigurableCooldown::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
    ApplyConfigurableCooldown(Handle, ActorInfo, ActivationInfo, TriggerEventData);

    if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
    {
        EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
        return;
    }

    OnAbilityLogicExecuted(Handle, *ActorInfo, ActivationInfo, TriggerEventData);
}

float UGA_ConfigurableCooldown::ResolveCooldownDuration(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayEventData* TriggerEventData) const
{
    float CooldownSeconds = DefaultCooldown.GetValueAtLevel(GetAbilityLevel());

    if (TriggerEventData)
    {
        // Allow event payloads to provide a direct cooldown override.
        if (!FMath::IsNearlyZero(TriggerEventData->EventMagnitude))
        {
            CooldownSeconds = TriggerEventData->EventMagnitude;
        }
    }

    return CooldownSeconds;
}

void UGA_ConfigurableCooldown::ApplyConfigurableCooldown(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) const
{
    if (!ActorInfo || !ActorInfo->AbilitySystemComponent.IsValid())
    {
        return;
    }

    TSubclassOf<UGameplayEffect> CooldownClass = CooldownEffect;
    if (!CooldownClass)
    {
        CooldownClass = GetCooldownGameplayEffect();
    }

    if (!CooldownClass)
    {
        return;
    }

    FGameplayEffectSpecHandle CooldownSpec = MakeOutgoingGameplayEffectSpec(CooldownClass, GetAbilityLevel());
    if (!CooldownSpec.IsValid() || !CooldownSpec.Data.IsValid())
    {
        return;
    }

    const float CooldownSeconds = ResolveCooldownDuration(ActorInfo, TriggerEventData);
    CooldownSpec.Data->SetSetByCallerMagnitude(CooldownSetByCallerName, CooldownSeconds);

    ApplyGameplayEffectSpecToOwner(Handle, ActorInfo, ActivationInfo, CooldownSpec);
}

bool UGA_ConfigurableCooldown::ApplyCooldown(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo) const
{
    // Cooldown is applied manually in ActivateAbility through ApplyConfigurableCooldown.
    return true;
}
