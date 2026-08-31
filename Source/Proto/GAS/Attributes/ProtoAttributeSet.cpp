// Sarillo Creative Co.


#include "ProtoAttributeSet.h"

#include "GameplayEffectExtension.h"
#include "Characters/ProtoCharacter.h"
#include "Characters/Player/Core/ProtoPlayerState.h"

UProtoAttributeSet::UProtoAttributeSet()
{
	InitMaxHealth(100.f);
	InitHealth(100.f);
	InitDamageResistance(0.f);
	InitDamageThreshold(0.f);
	InitCriticalChance(0.f);
	InitUnarmedDamage(0.f);
	InitMeleeDamage(0.f);
}

void UProtoAttributeSet::PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue)
{
	Super::PreAttributeChange(Attribute, NewValue);
	
	if (Attribute == GetHealthAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, GetMaxHealth());
	}
	else if (Attribute == GetMaxHealthAttribute())
	{
		NewValue = FMath::Max(0.f, NewValue);
	}
	else if (Attribute == GetDamageResistanceAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, 0.8f);
	}
	else if (Attribute == GetDamageThresholdAttribute())
	{
		NewValue = FMath::Max(0.f, NewValue);
	}
	else if (Attribute == GetCriticalChanceAttribute())
	{
		NewValue = FMath::Clamp(NewValue, 0.f, 1.f);
	}
	else if (Attribute == GetUnarmedDamageAttribute() || Attribute == GetMeleeDamageAttribute())
	{
		NewValue = FMath::Max(0.f, NewValue);
	}
}

void UProtoAttributeSet::PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data)
{
	Super::PostGameplayEffectExecute(Data);
	
	if (Data.EvaluatedData.Attribute == GetHealthAttribute() || Data.EvaluatedData.Attribute == GetMaxHealthAttribute())
	{
		const float PreClampHealth = GetHealth();

		ClampHealth();
		
		if (Data.EvaluatedData.Attribute == GetHealthAttribute())
		{
			const float AppliedMagnitude = Data.EvaluatedData.Magnitude;
			const float EstimatedOldHealth = PreClampHealth - AppliedMagnitude;
			
			if (AppliedMagnitude < 0.f && Data.Target.AbilityActorInfo.IsValid())
			{
				AProtoCharacter* DamagedCharacter = Cast<AProtoCharacter>(Data.Target.AbilityActorInfo->AvatarActor.Get());
				AActor* DamageSourceActor = Data.EffectSpec.GetContext().GetEffectCauser();
				if (!IsValid(DamageSourceActor))
				{
					DamageSourceActor = Data.EffectSpec.GetContext().GetInstigator();
				}

				if (IsValid(DamagedCharacter))
				{
					//DamagedCharacter->RecordLastDamageSource(DamageSourceActor);
				}
			}

			UE_LOG(LogTemp, Log, TEXT("ProtoAttributeSet: Health changed %.f -> %.f. Magnitude=%.f"),
				EstimatedOldHealth,
				GetHealth(),
				AppliedMagnitude);
		}

		if (Data.Target.AbilityActorInfo.IsValid())
		{
			AProtoCharacter* ChangedCharacter = Cast<AProtoCharacter>(Data.Target.AbilityActorInfo->AvatarActor.Get());
			AProtoPlayerState* ProtoPlayerState = IsValid(ChangedCharacter)
				? ChangedCharacter->GetPlayerState<AProtoPlayerState>()
				: nullptr;
			if (IsValid(ProtoPlayerState))
			{
				ProtoPlayerState->RefreshPlayerDerivedStats();
			}
		}
	}
	else if (Data.EvaluatedData.Attribute == GetDamageResistanceAttribute()
		|| Data.EvaluatedData.Attribute == GetDamageThresholdAttribute()
		|| Data.EvaluatedData.Attribute == GetCriticalChanceAttribute()
		|| Data.EvaluatedData.Attribute == GetUnarmedDamageAttribute()
		|| Data.EvaluatedData.Attribute == GetMeleeDamageAttribute())
	{
		ClampCombatStats();
	}
}

void UProtoAttributeSet::ClampHealth()
{
	SetMaxHealth(FMath::Max(0.f, GetMaxHealth()));
	SetHealth(FMath::Clamp(GetHealth(), 0.f, GetMaxHealth()));
}

void UProtoAttributeSet::ClampCombatStats()
{
	SetDamageResistance(FMath::Clamp(GetDamageResistance(), 0.f, 0.8f));
	SetDamageThreshold(FMath::Max(0.f, GetDamageThreshold()));
	SetCriticalChance(FMath::Clamp(GetCriticalChance(), 0.f, 1.f));
	SetUnarmedDamage(FMath::Max(0.f, GetUnarmedDamage()));
	SetMeleeDamage(FMath::Max(0.f, GetMeleeDamage()));
}
