// Sarillo Creative Co.

#include "Data/Items/ProtoArmorData.h"

#include "Data/Attributes/ProtoTalentData.h"

UProtoArmorData::UProtoArmorData()
{
	ItemCategory = EProtoItemCategory::Armor;
}

TArray<FText> UProtoArmorData::ValidateData() const
{
	TArray<FText> Warnings = Super::ValidateData();

	if (ArmorSlot == EProtoArmorSlot::None)
	{
		Warnings.Add(NSLOCTEXT("ProtoArmorValidation", "MissingArmorSlot", "ArmorSlot is None."));
	}

	if ((ArmorSlot == EProtoArmorSlot::Body || ArmorSlot == EProtoArmorSlot::FullBody) && BodyArmorType == EProtoBodyArmorType::None)
	{
		Warnings.Add(NSLOCTEXT("ProtoArmorValidation", "MissingBodyArmorType", "BodyArmorType is None for body/full body armor."));
	}

	if (ArmorSlot == EProtoArmorSlot::Headwear && HeadwearType == EProtoHeadwearType::None)
	{
		Warnings.Add(NSLOCTEXT("ProtoArmorValidation", "MissingHeadwearType", "HeadwearType is None for headwear."));
	}

	if (DamageResistance < 0.f || DamageResistance > 0.8f)
	{
		Warnings.Add(NSLOCTEXT("ProtoArmorValidation", "InvalidDamageResistance", "DamageResistance must be between 0 and 0.8."));
	}

	if (DamageThreshold < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoArmorValidation", "InvalidDamageThreshold", "DamageThreshold cannot be negative."));
	}

	if (MaxCondition < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoArmorValidation", "InvalidMaxCondition", "MaxCondition cannot be negative."));
	}

	if (StartingCondition > MaxCondition)
	{
		Warnings.Add(NSLOCTEXT("ProtoArmorValidation", "StartingConditionAboveMax", "StartingCondition is greater than MaxCondition."));
	}

	if (ConditionLossPerDamagePoint < 0.f)
	{
		Warnings.Add(NSLOCTEXT("ProtoArmorValidation", "InvalidConditionLossPerDamagePoint", "ConditionLossPerDamagePoint cannot be negative."));
	}

	for (int32 Index = 0; Index < HumanModifiers.Num(); ++Index)
	{
		if (HumanModifiers[Index].ModifierDelta == 0)
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoArmorValidation", "EmptyHumanModifier", "HumanModifiers[{0}] has no ModifierDelta."),
				FText::AsNumber(Index)));
		}
	}

	for (int32 Index = 0; Index < TalentModifiers.Num(); ++Index)
	{
		if (!IsValid(TalentModifiers[Index].TalentData))
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoArmorValidation", "MissingTalentModifierData", "TalentModifiers[{0}] has no TalentData."),
				FText::AsNumber(Index)));
		}

		if (TalentModifiers[Index].ModifierDelta == 0)
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoArmorValidation", "EmptyTalentModifier", "TalentModifiers[{0}] has no ModifierDelta."),
				FText::AsNumber(Index)));
		}
	}

	for (int32 Index = 0; Index < GameplayEffects.Num(); ++Index)
	{
		if (!GameplayEffects[Index])
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoArmorValidation", "MissingGameplayEffect", "GameplayEffects[{0}] is not set."),
				FText::AsNumber(Index)));
		}
	}

	if (IsValid(WorldMesh) && EquippedSocketName == NAME_None)
	{
		Warnings.Add(NSLOCTEXT("ProtoArmorValidation", "MissingEquippedSocket", "WorldMesh is set but EquippedSocketName is None."));
	}

	return Warnings;
}
