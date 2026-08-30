// Sarillo Creative Co.


#include "Characters/Player/Components/ProtoActiveEffectComponent.h"

#include "Characters/Player/Components/ProtoTalentComponent.h"
#include "Data/Attributes/ProtoTalentData.h"
#include "Data/Items/ProtoProvisionData.h"

UProtoActiveEffectComponent::UProtoActiveEffectComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UProtoActiveEffectComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	ClearActiveEffects();
	Super::EndPlay(EndPlayReason);
}

void UProtoActiveEffectComponent::InitializeActiveEffectDependencies(UProtoHumanComponent* NewHumanComponent,
	UProtoTalentComponent* NewTalentComponent)
{
	HumanComponent = NewHumanComponent;
	TalentComponent = NewTalentComponent;
}

bool UProtoActiveEffectComponent::ApplyProvisionActiveEffect(UProtoProvisionData* ProvisionData)
{
	if (!IsValid(ProvisionData) || ProvisionData->EffectDurationHours <= 0.f)
	{
		return false;
	}

	return ApplyProvisionActiveEffectWithDuration(ProvisionData, ProvisionData->EffectDurationHours);
}

bool UProtoActiveEffectComponent::ApplyProvisionActiveEffectWithDuration(UProtoProvisionData* ProvisionData, float RemainingHours)
{
	if (!IsValid(ProvisionData) || RemainingHours <= 0.f)
	{
		return false;
	}

	FProtoActiveEffect ActiveEffect;
	ActiveEffect.SourceProvisionData = ProvisionData;
	ActiveEffect.DisplayName = ProvisionData->DisplayName;
	ActiveEffect.RemainingHours = RemainingHours;

	for (const FProtoProvisionHumanEffect& HumanEffect : ProvisionData->HumanEffects)
	{
		if (HumanEffect.ModifierDelta == 0)
		{
			continue;
		}

		FProtoActiveHumanEffect ActiveHumanEffect;
		ActiveHumanEffect.HumanAttribute = HumanEffect.HumanAttribute;
		ActiveHumanEffect.AppliedModifierDelta = HumanEffect.ModifierDelta;
		ActiveEffect.HumanEffects.Add(ActiveHumanEffect);
	}

	for (const FProtoProvisionTalentEffect& TalentEffect : ProvisionData->TalentEffects)
	{
		if (!IsValid(TalentEffect.TalentData.Get()) || TalentEffect.ValueDelta == 0)
		{
			continue;
		}

		FProtoActiveTalentEffect ActiveTalentEffect;
		ActiveTalentEffect.TalentData = TalentEffect.TalentData;
		ActiveTalentEffect.AppliedModifierDelta = TalentEffect.ValueDelta;
		ActiveEffect.TalentEffects.Add(ActiveTalentEffect);
	}

	if (ActiveEffect.HumanEffects.IsEmpty() && ActiveEffect.TalentEffects.IsEmpty())
	{
		return false;
	}

	ApplyActiveEffectModifiers(ActiveEffect);
	if (ActiveEffect.HumanEffects.IsEmpty() && ActiveEffect.TalentEffects.IsEmpty())
	{
		return false;
	}

	ActiveEffects.Add(ActiveEffect);
	OnActiveEffectsChanged.Broadcast();

	UE_LOG(LogTemp, Log, TEXT("Active effect applied: %s RemainingHours=%.2f HumanEffects=%d TalentEffects=%d."),
		*ActiveEffect.DisplayName.ToString(),
		ActiveEffect.RemainingHours,
		ActiveEffect.HumanEffects.Num(),
		ActiveEffect.TalentEffects.Num());

	return true;
}

void UProtoActiveEffectComponent::AdvanceActiveEffectsHours(float Hours)
{
	const float ClampedHours = FMath::Max(0.f, Hours);
	if (ClampedHours <= 0.f || ActiveEffects.IsEmpty())
	{
		return;
	}

	bool bChanged = false;
	for (int32 Index = ActiveEffects.Num() - 1; Index >= 0; --Index)
	{
		ActiveEffects[Index].RemainingHours = FMath::Max(0.f, ActiveEffects[Index].RemainingHours - ClampedHours);
		if (ActiveEffects[Index].RemainingHours <= 0.f)
		{
			RemoveActiveEffectAt(Index);
			bChanged = true;
		}
	}

	if (bChanged)
	{
		OnActiveEffectsChanged.Broadcast();
	}
}

void UProtoActiveEffectComponent::ClearActiveEffects()
{
	if (ActiveEffects.IsEmpty())
	{
		return;
	}

	for (const FProtoActiveEffect& ActiveEffect : ActiveEffects)
	{
		RemoveActiveEffectModifiers(ActiveEffect);
	}

	ActiveEffects.Reset();
	OnActiveEffectsChanged.Broadcast();
}

FProtoSavedActiveEffectState UProtoActiveEffectComponent::MakeSaveData() const
{
	FProtoSavedActiveEffectState SaveData;

	for (const FProtoActiveEffect& ActiveEffect : ActiveEffects)
	{
		if (!IsValid(ActiveEffect.SourceProvisionData) || ActiveEffect.RemainingHours <= 0.f)
		{
			continue;
		}

		FProtoSavedActiveEffect SavedActiveEffect;
		SavedActiveEffect.SourceProvisionData = ActiveEffect.SourceProvisionData;
		SavedActiveEffect.RemainingHours = ActiveEffect.RemainingHours;
		SavedActiveEffect.HumanEffects = ActiveEffect.HumanEffects;
		SavedActiveEffect.TalentEffects = ActiveEffect.TalentEffects;
		SaveData.ActiveEffects.Add(SavedActiveEffect);
	}

	return SaveData;
}

void UProtoActiveEffectComponent::ApplySaveData(const FProtoSavedActiveEffectState& SaveData)
{
	ClearActiveEffects();

	for (const FProtoSavedActiveEffect& SavedActiveEffect : SaveData.ActiveEffects)
	{
		UProtoProvisionData* ProvisionData = SavedActiveEffect.SourceProvisionData.LoadSynchronous();
		if (!IsValid(ProvisionData) || SavedActiveEffect.RemainingHours <= 0.f)
		{
			continue;
		}

		FProtoActiveEffect ActiveEffect;
		ActiveEffect.SourceProvisionData = ProvisionData;
		ActiveEffect.DisplayName = ProvisionData->DisplayName;
		ActiveEffect.RemainingHours = SavedActiveEffect.RemainingHours;
		ActiveEffect.HumanEffects = SavedActiveEffect.HumanEffects;
		ActiveEffect.TalentEffects = SavedActiveEffect.TalentEffects;

		for (FProtoActiveTalentEffect& TalentEffect : ActiveEffect.TalentEffects)
		{
			if (IsValid(TalentComponent) && IsValid(TalentEffect.TalentData.Get()) && TalentEffect.AppliedModifierDelta != 0)
			{
				const int32 OldModifier = TalentComponent->GetTalentModifier(TalentEffect.TalentData);
				TalentComponent->AddTalentModifierDelta(TalentEffect.TalentData, TalentEffect.AppliedModifierDelta);
				TalentEffect.AppliedModifierDelta = TalentComponent->GetTalentModifier(TalentEffect.TalentData) - OldModifier;
			}
		}

		ActiveEffects.Add(ActiveEffect);
	}

	OnActiveEffectsChanged.Broadcast();
}

void UProtoActiveEffectComponent::RemoveActiveEffectAt(int32 ActiveEffectIndex)
{
	if (!ActiveEffects.IsValidIndex(ActiveEffectIndex))
	{
		return;
	}

	const FProtoActiveEffect ActiveEffect = ActiveEffects[ActiveEffectIndex];
	RemoveActiveEffectModifiers(ActiveEffect);
	ActiveEffects.RemoveAt(ActiveEffectIndex);

	UE_LOG(LogTemp, Log, TEXT("Active effect expired: %s."), *ActiveEffect.DisplayName.ToString());
}

void UProtoActiveEffectComponent::ApplyActiveEffectModifiers(FProtoActiveEffect& ActiveEffect)
{
	for (int32 Index = ActiveEffect.HumanEffects.Num() - 1; Index >= 0; --Index)
	{
		FProtoActiveHumanEffect& HumanEffect = ActiveEffect.HumanEffects[Index];
		if (!IsValid(HumanComponent) || HumanEffect.AppliedModifierDelta == 0)
		{
			ActiveEffect.HumanEffects.RemoveAt(Index);
			continue;
		}

		const int32 OldModifier = HumanComponent->GetModifier(HumanEffect.HumanAttribute);
		HumanComponent->AddModifierDelta(HumanEffect.HumanAttribute, HumanEffect.AppliedModifierDelta);
		HumanEffect.AppliedModifierDelta = HumanComponent->GetModifier(HumanEffect.HumanAttribute) - OldModifier;
		if (HumanEffect.AppliedModifierDelta == 0)
		{
			ActiveEffect.HumanEffects.RemoveAt(Index);
		}
	}

	for (int32 Index = ActiveEffect.TalentEffects.Num() - 1; Index >= 0; --Index)
	{
		FProtoActiveTalentEffect& TalentEffect = ActiveEffect.TalentEffects[Index];
		if (!IsValid(TalentComponent) || !IsValid(TalentEffect.TalentData.Get()) || TalentEffect.AppliedModifierDelta == 0)
		{
			ActiveEffect.TalentEffects.RemoveAt(Index);
			continue;
		}

		const int32 OldModifier = TalentComponent->GetTalentModifier(TalentEffect.TalentData);
		TalentComponent->AddTalentModifierDelta(TalentEffect.TalentData, TalentEffect.AppliedModifierDelta);
		TalentEffect.AppliedModifierDelta = TalentComponent->GetTalentModifier(TalentEffect.TalentData) - OldModifier;
		if (TalentEffect.AppliedModifierDelta == 0)
		{
			ActiveEffect.TalentEffects.RemoveAt(Index);
		}
	}
}

void UProtoActiveEffectComponent::RemoveActiveEffectModifiers(const FProtoActiveEffect& ActiveEffect)
{
	for (const FProtoActiveHumanEffect& HumanEffect : ActiveEffect.HumanEffects)
	{
		if (IsValid(HumanComponent) && HumanEffect.AppliedModifierDelta != 0)
		{
			HumanComponent->AddModifierDelta(HumanEffect.HumanAttribute, -HumanEffect.AppliedModifierDelta);
		}
	}

	for (const FProtoActiveTalentEffect& TalentEffect : ActiveEffect.TalentEffects)
	{
		if (IsValid(TalentComponent) && IsValid(TalentEffect.TalentData.Get()) && TalentEffect.AppliedModifierDelta != 0)
		{
			TalentComponent->AddTalentModifierDelta(TalentEffect.TalentData, -TalentEffect.AppliedModifierDelta);
		}
	}
}
