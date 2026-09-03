// Sarillo Creative Co.


#include "Characters/Player/Components/ProtoActiveEffectComponent.h"

#include "Characters/Player/Components/ProtoPerkComponent.h"
#include "Characters/Player/Components/ProtoTalentComponent.h"
#include "Characters/Player/Core/ProtoPlayerState.h"
#include "Data/Attributes/ProtoTalentData.h"
#include "Data/Items/ProtoProvisionData.h"

UProtoActiveEffectComponent::UProtoActiveEffectComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
	PrimaryComponentTick.TickInterval = 0.25f;
}

void UProtoActiveEffectComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	AdvanceActiveEffectsSeconds(DeltaTime);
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
	if (!IsValid(ProvisionData) || ProvisionData->EffectDurationSeconds <= 0.f)
	{
		return false;
	}

	float EffectDurationSeconds = ProvisionData->EffectDurationSeconds;
	if (const AProtoPlayerState* ProtoPlayerState = Cast<AProtoPlayerState>(GetOwner()))
	{
		if (const UProtoPerkComponent* PerkComponent = ProtoPlayerState->GetPerkComponent())
		{
			EffectDurationSeconds *= PerkComponent->GetDrugActiveEffectDurationMultiplier(ProvisionData);
		}
	}

	return ApplyProvisionActiveEffectWithDuration(ProvisionData, EffectDurationSeconds);
}

void UProtoActiveEffectComponent::HandleProvisionConsumedForDependency(UProtoProvisionData* ProvisionData)
{
	if (!IsValid(ProvisionData) || !ProvisionData->bCanCauseDependency)
	{
		return;
	}

	const int32 ExistingDependencyIndex = FindDependencyIndex(ProvisionData);
	if (Dependencies.IsValidIndex(ExistingDependencyIndex))
	{
		FProtoDependencyEffect& ExistingDependency = Dependencies[ExistingDependencyIndex];
		ResetDependencyWithdrawal(ExistingDependency);
		ExistingDependency.SecondsUntilWithdrawal = FMath::Max(0.f, ProvisionData->WithdrawalStartsAfterSeconds);
		UpdateActiveEffectTickEnabled();
		OnActiveEffectsChanged.Broadcast();

		UE_LOG(LogTemp, Log, TEXT("Dependency use reset withdrawal timer: %s SecondsUntilWithdrawal=%.2f."),
			*ExistingDependency.DisplayName.ToString(),
			ExistingDependency.SecondsUntilWithdrawal);
		return;
	}

	float EffectiveDependencyChance = ProvisionData->DependencyChance;
	if (const AProtoPlayerState* ProtoPlayerState = Cast<AProtoPlayerState>(GetOwner()))
	{
		if (const UProtoPerkComponent* PerkComponent = ProtoPlayerState->GetPerkComponent())
		{
			EffectiveDependencyChance *= PerkComponent->GetDrugDependencyChanceMultiplier(ProvisionData);
		}
	}

	EffectiveDependencyChance = FMath::Clamp(EffectiveDependencyChance, 0.f, 1.f);
	if (EffectiveDependencyChance <= 0.f || FMath::FRand() > EffectiveDependencyChance)
	{
		return;
	}

	FProtoDependencyEffect NewDependency;
	NewDependency.SourceProvisionData = ProvisionData;
	NewDependency.DisplayName = ProvisionData->DisplayName;
	NewDependency.SecondsUntilWithdrawal = FMath::Max(0.f, ProvisionData->WithdrawalStartsAfterSeconds);
	Dependencies.Add(NewDependency);
	UpdateActiveEffectTickEnabled();
	OnActiveEffectsChanged.Broadcast();

	UE_LOG(LogTemp, Log, TEXT("Dependency started: %s SecondsUntilWithdrawal=%.2f."),
		*NewDependency.DisplayName.ToString(),
		NewDependency.SecondsUntilWithdrawal);
}

bool UProtoActiveEffectComponent::CureDependency(UProtoProvisionData* ProvisionData)
{
	const int32 DependencyIndex = FindDependencyIndex(ProvisionData);
	if (!Dependencies.IsValidIndex(DependencyIndex))
	{
		return false;
	}

	FProtoDependencyEffect& Dependency = Dependencies[DependencyIndex];
	RemoveWithdrawal(Dependency);

	const FText CuredDependencyName = Dependency.DisplayName;
	Dependencies.RemoveAt(DependencyIndex);
	UpdateActiveEffectTickEnabled();
	OnActiveEffectsChanged.Broadcast();

	UE_LOG(LogTemp, Log, TEXT("Dependency cured: %s."), *CuredDependencyName.ToString());
	return true;
}

bool UProtoActiveEffectComponent::ApplyProvisionActiveEffectWithDuration(UProtoProvisionData* ProvisionData, float RemainingSeconds)
{
	if (!IsValid(ProvisionData) || RemainingSeconds <= 0.f)
	{
		return false;
	}

	FProtoActiveEffect ActiveEffect;
	ActiveEffect.SourceProvisionData = ProvisionData;
	ActiveEffect.DisplayName = ProvisionData->DisplayName;
	ActiveEffect.RemainingSeconds = RemainingSeconds;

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
	UpdateActiveEffectTickEnabled();
	OnActiveEffectsChanged.Broadcast();

	UE_LOG(LogTemp, Log, TEXT("Active effect applied: %s RemainingSeconds=%.2f HumanEffects=%d TalentEffects=%d."),
		*ActiveEffect.DisplayName.ToString(),
		ActiveEffect.RemainingSeconds,
		ActiveEffect.HumanEffects.Num(),
		ActiveEffect.TalentEffects.Num());

	return true;
}

void UProtoActiveEffectComponent::AdvanceActiveEffectsSeconds(float Seconds)
{
	const float ClampedSeconds = FMath::Max(0.f, Seconds);
	if (ClampedSeconds <= 0.f)
	{
		return;
	}

	if (ActiveEffects.IsEmpty() && Dependencies.IsEmpty())
	{
		UpdateActiveEffectTickEnabled();
		return;
	}

	bool bChanged = false;
	for (int32 Index = ActiveEffects.Num() - 1; Index >= 0; --Index)
	{
		ActiveEffects[Index].RemainingSeconds = FMath::Max(0.f, ActiveEffects[Index].RemainingSeconds - ClampedSeconds);
		if (ActiveEffects[Index].RemainingSeconds <= 0.f)
		{
			RemoveActiveEffectAt(Index);
			bChanged = true;
		}
	}

	for (FProtoDependencyEffect& Dependency : Dependencies)
	{
		if (Dependency.bWithdrawalActive)
		{
			continue;
		}

		Dependency.SecondsUntilWithdrawal = FMath::Max(0.f, Dependency.SecondsUntilWithdrawal - ClampedSeconds);
		if (Dependency.SecondsUntilWithdrawal <= 0.f)
		{
			ApplyWithdrawal(Dependency);
			bChanged = true;
		}
	}

	if (bChanged)
	{
		UpdateActiveEffectTickEnabled();
		OnActiveEffectsChanged.Broadcast();
	}
}

void UProtoActiveEffectComponent::ClearActiveEffects()
{
	if (ActiveEffects.IsEmpty() && Dependencies.IsEmpty())
	{
		UpdateActiveEffectTickEnabled();
		return;
	}

	for (const FProtoActiveEffect& ActiveEffect : ActiveEffects)
	{
		RemoveActiveEffectModifiers(ActiveEffect);
	}

	ActiveEffects.Reset();
	for (FProtoDependencyEffect& Dependency : Dependencies)
	{
		RemoveWithdrawal(Dependency);
	}
	Dependencies.Reset();
	UpdateActiveEffectTickEnabled();
	OnActiveEffectsChanged.Broadcast();
}

FProtoSavedActiveEffectState UProtoActiveEffectComponent::MakeSaveData() const
{
	FProtoSavedActiveEffectState SaveData;

	for (const FProtoActiveEffect& ActiveEffect : ActiveEffects)
	{
		if (!IsValid(ActiveEffect.SourceProvisionData.Get()) || ActiveEffect.RemainingSeconds <= 0.f)
		{
			continue;
		}

		FProtoSavedActiveEffect SavedActiveEffect;
		SavedActiveEffect.SourceProvisionData = ActiveEffect.SourceProvisionData;
		SavedActiveEffect.RemainingSeconds = ActiveEffect.RemainingSeconds;
		SavedActiveEffect.HumanEffects = ActiveEffect.HumanEffects;
		SavedActiveEffect.TalentEffects = ActiveEffect.TalentEffects;
		SaveData.ActiveEffects.Add(SavedActiveEffect);
	}

	for (const FProtoDependencyEffect& Dependency : Dependencies)
	{
		if (!IsValid(Dependency.SourceProvisionData.Get()))
		{
			continue;
		}

		FProtoSavedDependencyEffect SavedDependency;
		SavedDependency.SourceProvisionData = Dependency.SourceProvisionData;
		SavedDependency.SecondsUntilWithdrawal = Dependency.SecondsUntilWithdrawal;
		SavedDependency.bWithdrawalActive = Dependency.bWithdrawalActive;
		SavedDependency.AppliedWithdrawalHumanEffects = Dependency.AppliedWithdrawalHumanEffects;
		SavedDependency.AppliedWithdrawalTalentEffects = Dependency.AppliedWithdrawalTalentEffects;
		SaveData.Dependencies.Add(SavedDependency);
	}

	return SaveData;
}

void UProtoActiveEffectComponent::ApplySaveData(const FProtoSavedActiveEffectState& SaveData)
{
	ClearActiveEffects();

	for (const FProtoSavedActiveEffect& SavedActiveEffect : SaveData.ActiveEffects)
	{
		UProtoProvisionData* ProvisionData = SavedActiveEffect.SourceProvisionData.LoadSynchronous();
		if (!IsValid(ProvisionData) || SavedActiveEffect.RemainingSeconds <= 0.f)
		{
			continue;
		}

		FProtoActiveEffect ActiveEffect;
		ActiveEffect.SourceProvisionData = ProvisionData;
		ActiveEffect.DisplayName = ProvisionData->DisplayName;
		ActiveEffect.RemainingSeconds = SavedActiveEffect.RemainingSeconds;
		ActiveEffect.HumanEffects = SavedActiveEffect.HumanEffects;
		ActiveEffect.TalentEffects = SavedActiveEffect.TalentEffects;

		for (FProtoActiveHumanEffect& HumanEffect : ActiveEffect.HumanEffects)
		{
			if (IsValid(HumanComponent) && HumanEffect.AppliedModifierDelta != 0)
			{
				const int32 OldModifier = HumanComponent->GetModifier(HumanEffect.HumanAttribute);
				HumanComponent->AddModifierDelta(HumanEffect.HumanAttribute, HumanEffect.AppliedModifierDelta);
				HumanEffect.AppliedModifierDelta = HumanComponent->GetModifier(HumanEffect.HumanAttribute) - OldModifier;
			}
		}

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

	for (const FProtoSavedDependencyEffect& SavedDependency : SaveData.Dependencies)
	{
		UProtoProvisionData* ProvisionData = SavedDependency.SourceProvisionData.LoadSynchronous();
		if (!IsValid(ProvisionData))
		{
			continue;
		}

		FProtoDependencyEffect Dependency;
		Dependency.SourceProvisionData = ProvisionData;
		Dependency.DisplayName = ProvisionData->DisplayName;
		Dependency.SecondsUntilWithdrawal = FMath::Max(0.f, SavedDependency.SecondsUntilWithdrawal);
		Dependency.bWithdrawalActive = SavedDependency.bWithdrawalActive;
		Dependency.AppliedWithdrawalHumanEffects = SavedDependency.AppliedWithdrawalHumanEffects;
		Dependency.AppliedWithdrawalTalentEffects = SavedDependency.AppliedWithdrawalTalentEffects;

		for (FProtoActiveHumanEffect& HumanEffect : Dependency.AppliedWithdrawalHumanEffects)
		{
			if (Dependency.bWithdrawalActive && IsValid(HumanComponent) && HumanEffect.AppliedModifierDelta != 0)
			{
				const int32 OldModifier = HumanComponent->GetModifier(HumanEffect.HumanAttribute);
				HumanComponent->AddModifierDelta(HumanEffect.HumanAttribute, HumanEffect.AppliedModifierDelta);
				HumanEffect.AppliedModifierDelta = HumanComponent->GetModifier(HumanEffect.HumanAttribute) - OldModifier;
			}
		}

		for (FProtoActiveTalentEffect& TalentEffect : Dependency.AppliedWithdrawalTalentEffects)
		{
			if (Dependency.bWithdrawalActive && IsValid(TalentComponent) && IsValid(TalentEffect.TalentData.Get()) && TalentEffect.AppliedModifierDelta != 0)
			{
				const int32 OldModifier = TalentComponent->GetTalentModifier(TalentEffect.TalentData);
				TalentComponent->AddTalentModifierDelta(TalentEffect.TalentData, TalentEffect.AppliedModifierDelta);
				TalentEffect.AppliedModifierDelta = TalentComponent->GetTalentModifier(TalentEffect.TalentData) - OldModifier;
			}
		}

		Dependencies.Add(Dependency);
	}

	UpdateActiveEffectTickEnabled();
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

int32 UProtoActiveEffectComponent::FindDependencyIndex(const UProtoProvisionData* ProvisionData) const
{
	if (!IsValid(ProvisionData))
	{
		return INDEX_NONE;
	}

	for (int32 Index = 0; Index < Dependencies.Num(); ++Index)
	{
		if (Dependencies[Index].SourceProvisionData == ProvisionData)
		{
			return Index;
		}
	}

	return INDEX_NONE;
}

void UProtoActiveEffectComponent::ResetDependencyWithdrawal(FProtoDependencyEffect& Dependency)
{
	if (!Dependency.bWithdrawalActive)
	{
		return;
	}

	RemoveWithdrawal(Dependency);
}

void UProtoActiveEffectComponent::ApplyWithdrawal(FProtoDependencyEffect& Dependency)
{
	if (Dependency.bWithdrawalActive || !IsValid(Dependency.SourceProvisionData.Get()))
	{
		return;
	}

	Dependency.AppliedWithdrawalHumanEffects.Reset();
	Dependency.AppliedWithdrawalTalentEffects.Reset();

	for (const FProtoProvisionHumanEffect& HumanEffect : Dependency.SourceProvisionData->WithdrawalHumanEffects)
	{
		if (!IsValid(HumanComponent) || HumanEffect.ModifierDelta == 0)
		{
			continue;
		}

		const int32 OldModifier = HumanComponent->GetModifier(HumanEffect.HumanAttribute);
		HumanComponent->AddModifierDelta(HumanEffect.HumanAttribute, HumanEffect.ModifierDelta);
		const int32 AppliedDelta = HumanComponent->GetModifier(HumanEffect.HumanAttribute) - OldModifier;
		if (AppliedDelta != 0)
		{
			FProtoActiveHumanEffect ActiveHumanEffect;
			ActiveHumanEffect.HumanAttribute = HumanEffect.HumanAttribute;
			ActiveHumanEffect.AppliedModifierDelta = AppliedDelta;
			Dependency.AppliedWithdrawalHumanEffects.Add(ActiveHumanEffect);
		}
	}

	for (const FProtoProvisionTalentEffect& TalentEffect : Dependency.SourceProvisionData->WithdrawalTalentEffects)
	{
		if (!IsValid(TalentComponent) || !IsValid(TalentEffect.TalentData.Get()) || TalentEffect.ValueDelta == 0)
		{
			continue;
		}

		const int32 OldModifier = TalentComponent->GetTalentModifier(TalentEffect.TalentData);
		TalentComponent->AddTalentModifierDelta(TalentEffect.TalentData, TalentEffect.ValueDelta);
		const int32 AppliedDelta = TalentComponent->GetTalentModifier(TalentEffect.TalentData) - OldModifier;
		if (AppliedDelta != 0)
		{
			FProtoActiveTalentEffect ActiveTalentEffect;
			ActiveTalentEffect.TalentData = TalentEffect.TalentData;
			ActiveTalentEffect.AppliedModifierDelta = AppliedDelta;
			Dependency.AppliedWithdrawalTalentEffects.Add(ActiveTalentEffect);
		}
	}

	Dependency.bWithdrawalActive = !Dependency.AppliedWithdrawalHumanEffects.IsEmpty() || !Dependency.AppliedWithdrawalTalentEffects.IsEmpty();
	if (Dependency.bWithdrawalActive)
	{
		UE_LOG(LogTemp, Log, TEXT("Dependency withdrawal active: %s."), *Dependency.DisplayName.ToString());
	}

	UpdateActiveEffectTickEnabled();
}

void UProtoActiveEffectComponent::RemoveWithdrawal(FProtoDependencyEffect& Dependency)
{
	for (const FProtoActiveHumanEffect& HumanEffect : Dependency.AppliedWithdrawalHumanEffects)
	{
		if (IsValid(HumanComponent) && HumanEffect.AppliedModifierDelta != 0)
		{
			HumanComponent->AddModifierDelta(HumanEffect.HumanAttribute, -HumanEffect.AppliedModifierDelta);
		}
	}

	for (const FProtoActiveTalentEffect& TalentEffect : Dependency.AppliedWithdrawalTalentEffects)
	{
		if (IsValid(TalentComponent) && IsValid(TalentEffect.TalentData.Get()) && TalentEffect.AppliedModifierDelta != 0)
		{
			TalentComponent->AddTalentModifierDelta(TalentEffect.TalentData, -TalentEffect.AppliedModifierDelta);
		}
	}

	Dependency.AppliedWithdrawalHumanEffects.Reset();
	Dependency.AppliedWithdrawalTalentEffects.Reset();
	Dependency.bWithdrawalActive = false;
	UpdateActiveEffectTickEnabled();
}

void UProtoActiveEffectComponent::UpdateActiveEffectTickEnabled()
{
	SetComponentTickEnabled(HasActiveEffectTimers());
}

bool UProtoActiveEffectComponent::HasActiveEffectTimers() const
{
	if (!ActiveEffects.IsEmpty())
	{
		return true;
	}

	for (const FProtoDependencyEffect& Dependency : Dependencies)
	{
		if (!Dependency.bWithdrawalActive)
		{
			return true;
		}
	}

	return false;
}
