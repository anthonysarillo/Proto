// Sarillo Creative Co.

#include "Characters/Player/Components/ProtoHumanComponent.h"

UProtoHumanComponent::UProtoHumanComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

int32 UProtoHumanComponent::GetBaseValue(EProtoHumanAttribute HumanAttribute) const
{
	return GetAttributeValue(HumanAttribute).BaseValue;
}

int32 UProtoHumanComponent::GetModifier(EProtoHumanAttribute HumanAttribute) const
{
	return GetAttributeValue(HumanAttribute).Modifier;
}

int32 UProtoHumanComponent::GetEffectiveValue(EProtoHumanAttribute HumanAttribute) const
{
	const FProtoHumanAttributeValue& AttributeValue = GetAttributeValue(HumanAttribute);
	return FMath::Clamp(AttributeValue.BaseValue + AttributeValue.Modifier, 1, 10);
}

FText UProtoHumanComponent::GetHumanAttributeDisplayName(EProtoHumanAttribute HumanAttribute)
{
	switch (HumanAttribute)
	{
	case EProtoHumanAttribute::Heart:
		return NSLOCTEXT("ProtoHuman", "HeartName", "Heart");
	case EProtoHumanAttribute::Utility:
		return NSLOCTEXT("ProtoHuman", "UtilityName", "Utility");
	case EProtoHumanAttribute::Muscle:
		return NSLOCTEXT("ProtoHuman", "MuscleName", "Muscle");
	case EProtoHumanAttribute::Acumen:
		return NSLOCTEXT("ProtoHuman", "AcumenName", "Acumen");
	case EProtoHumanAttribute::Nerve:
		return NSLOCTEXT("ProtoHuman", "NerveName", "Nerve");
	default:
		return NSLOCTEXT("ProtoHuman", "UnknownName", "Human");
	}
}

void UProtoHumanComponent::SetBaseValue(EProtoHumanAttribute HumanAttribute, int32 NewBaseValue)
{
	FProtoHumanAttributeValue& AttributeValue = GetMutableAttributeValue(HumanAttribute);
	AttributeValue.BaseValue = NewBaseValue;
	ClampAttributeValue(AttributeValue);
	OnHumanAttributesChanged.Broadcast();
}

void UProtoHumanComponent::SetModifier(EProtoHumanAttribute HumanAttribute, int32 NewModifier)
{
	FProtoHumanAttributeValue& AttributeValue = GetMutableAttributeValue(HumanAttribute);
	AttributeValue.Modifier = NewModifier;
	ClampAttributeValue(AttributeValue);
	OnHumanAttributesChanged.Broadcast();
}

void UProtoHumanComponent::AddModifierDelta(EProtoHumanAttribute HumanAttribute, int32 ModifierDelta)
{
	if (ModifierDelta == 0)
	{
		return;
	}

	FProtoHumanAttributeValue& AttributeValue = GetMutableAttributeValue(HumanAttribute);
	const int32 OldModifier = AttributeValue.Modifier;
	AttributeValue.Modifier += ModifierDelta;
	ClampAttributeValue(AttributeValue);
	if (AttributeValue.Modifier != OldModifier)
	{
		OnHumanAttributesChanged.Broadcast();
	}
}

FProtoSavedHumanState UProtoHumanComponent::MakeSaveData() const
{
	FProtoSavedHumanState SaveData;
	SaveData.Heart = Heart;
	SaveData.Utility = Utility;
	SaveData.Muscle = Muscle;
	SaveData.Acumen = Acumen;
	SaveData.Nerve = Nerve;
	return SaveData;
}

void UProtoHumanComponent::ApplySaveData(const FProtoSavedHumanState& SaveData)
{
	Heart = SaveData.Heart;
	Utility = SaveData.Utility;
	Muscle = SaveData.Muscle;
	Acumen = SaveData.Acumen;
	Nerve = SaveData.Nerve;
	ClampAllValues();
	OnHumanAttributesChanged.Broadcast();
}

FProtoHumanAttributeValue& UProtoHumanComponent::GetMutableAttributeValue(EProtoHumanAttribute HumanAttribute)
{
	switch (HumanAttribute)
	{
	case EProtoHumanAttribute::Heart:
		return Heart;
	case EProtoHumanAttribute::Utility:
		return Utility;
	case EProtoHumanAttribute::Muscle:
		return Muscle;
	case EProtoHumanAttribute::Acumen:
		return Acumen;
	case EProtoHumanAttribute::Nerve:
		return Nerve;
	default:
		return Heart;
	}
}

const FProtoHumanAttributeValue& UProtoHumanComponent::GetAttributeValue(EProtoHumanAttribute HumanAttribute) const
{
	switch (HumanAttribute)
	{
	case EProtoHumanAttribute::Heart:
		return Heart;
	case EProtoHumanAttribute::Utility:
		return Utility;
	case EProtoHumanAttribute::Muscle:
		return Muscle;
	case EProtoHumanAttribute::Acumen:
		return Acumen;
	case EProtoHumanAttribute::Nerve:
		return Nerve;
	default:
		return Heart;
	}
}

void UProtoHumanComponent::ClampAttributeValue(FProtoHumanAttributeValue& AttributeValue) const
{
	AttributeValue.BaseValue = FMath::Clamp(AttributeValue.BaseValue, 1, 10);
	AttributeValue.Modifier = FMath::Clamp(AttributeValue.Modifier, 1 - AttributeValue.BaseValue, 10 - AttributeValue.BaseValue);
}

void UProtoHumanComponent::ClampAllValues()
{
	ClampAttributeValue(Heart);
	ClampAttributeValue(Utility);
	ClampAttributeValue(Muscle);
	ClampAttributeValue(Acumen);
	ClampAttributeValue(Nerve);
}
