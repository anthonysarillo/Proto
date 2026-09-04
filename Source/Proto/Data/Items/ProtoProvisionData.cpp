// Sarillo Creative Co.

#include "Data/Items/ProtoProvisionData.h"

#include "Data/Attributes/ProtoTalentData.h"

namespace
{
	FText MakeSignedEffectAmountText(float Value)
	{
		const int32 RoundedValue = FMath::RoundToInt(Value);
		return FText::FromString(FString::Printf(TEXT("%+d"), RoundedValue));
	}

	void AppendProvisionEffectLine(TArray<FText>& Lines, const FText& Label, float Value)
	{
		if (FMath::IsNearlyZero(Value))
		{
			return;
		}

		const FText SignedValueText = MakeSignedEffectAmountText(Value);
		Lines.Add(FText::Format(NSLOCTEXT("ProtoProvision", "UseEffectLineFormat", "{0} {1}"), Label, SignedValueText));
	}

	FText GetBodyPartText(EProtoBodyPart BodyPart)
	{
		switch (BodyPart)
		{
		case EProtoBodyPart::Head:
			return NSLOCTEXT("ProtoProvision", "HeadBodyPartLabel", "Head");
		case EProtoBodyPart::Torso:
			return NSLOCTEXT("ProtoProvision", "TorsoBodyPartLabel", "Torso");
		case EProtoBodyPart::LeftArm:
			return NSLOCTEXT("ProtoProvision", "LeftArmBodyPartLabel", "Left Arm");
		case EProtoBodyPart::RightArm:
			return NSLOCTEXT("ProtoProvision", "RightArmBodyPartLabel", "Right Arm");
		case EProtoBodyPart::LeftLeg:
			return NSLOCTEXT("ProtoProvision", "LeftLegBodyPartLabel", "Left Leg");
		case EProtoBodyPart::RightLeg:
			return NSLOCTEXT("ProtoProvision", "RightLegBodyPartLabel", "Right Leg");
		case EProtoBodyPart::None:
		default:
			return NSLOCTEXT("ProtoProvision", "AllBodyPartsLabel", "Body Condition");
		}
	}

	FText GetProvisionHumanAttributeText(EProtoHumanAttribute HumanAttribute)
	{
		switch (HumanAttribute)
		{
		case EProtoHumanAttribute::Heart:
			return NSLOCTEXT("ProtoProvision", "HeartLabel", "Heart");
		case EProtoHumanAttribute::Utility:
			return NSLOCTEXT("ProtoProvision", "UtilityLabel", "Utility");
		case EProtoHumanAttribute::Muscle:
			return NSLOCTEXT("ProtoProvision", "MuscleLabel", "Muscle");
		case EProtoHumanAttribute::Acumen:
			return NSLOCTEXT("ProtoProvision", "AcumenLabel", "Acumen");
		case EProtoHumanAttribute::Nerve:
			return NSLOCTEXT("ProtoProvision", "NerveLabel", "Nerve");
		default:
			return NSLOCTEXT("ProtoProvision", "UnknownHumanAttributeLabel", "Human");
		}
	}
}

UProtoProvisionData::UProtoProvisionData()
{
	ItemCategory = EProtoItemCategory::Provision;
}

FText UProtoProvisionData::MakeUseEffectText() const
{
	TArray<FText> Lines;

	if (!FMath::IsNearlyZero(HealthDelta))
	{
		const FText HealthLabel = HealthDelta > 0.f
			? NSLOCTEXT("ProtoProvision", "HealthRestoredEffectLabel", "Health Restored")
			: NSLOCTEXT("ProtoProvision", "HealthNegatedEffectLabel", "Health Negated");
		Lines.Add(FText::Format(
			NSLOCTEXT("ProtoProvision", "HealthEffectFormat", "{0} {1}"),
			HealthLabel,
			MakeSignedEffectAmountText(HealthDelta)));
	}

	AppendProvisionEffectLine(Lines, NSLOCTEXT("ProtoProvision", "HungerEffectLabel", "Hunger"), HungerDelta);
	AppendProvisionEffectLine(Lines, NSLOCTEXT("ProtoProvision", "ThirstEffectLabel", "Thirst"), ThirstDelta);
	AppendProvisionEffectLine(Lines, NSLOCTEXT("ProtoProvision", "ExhaustionEffectLabel", "Exhaustion"), ExhaustionDelta);

	for (const FProtoProvisionHumanEffect& HumanEffect : HumanEffects)
	{
		if (HumanEffect.ModifierDelta == 0)
		{
			continue;
		}

		Lines.Add(FText::Format(
			NSLOCTEXT("ProtoProvision", "HumanEffectFormat", "{0} {1}"),
			GetProvisionHumanAttributeText(HumanEffect.HumanAttribute),
			MakeSignedEffectAmountText(HumanEffect.ModifierDelta)));
	}

	for (const FProtoProvisionTalentEffect& TalentEffect : TalentEffects)
	{
		if (!IsValid(TalentEffect.TalentData) || TalentEffect.ValueDelta == 0)
		{
			continue;
		}

		Lines.Add(FText::Format(
			NSLOCTEXT("ProtoProvision", "TalentEffectFormat", "{0} {1}"),
			TalentEffect.TalentData->DisplayName,
			MakeSignedEffectAmountText(TalentEffect.ValueDelta)));
	}

	AppendProvisionEffectLine(Lines, NSLOCTEXT("ProtoProvision", "AllBodyPartsEffectLabel", "Body Condition"), AllBodyPartsRestoreAmount);

	for (const FProtoProvisionBodyPartEffect& BodyPartEffect : BodyPartEffects)
	{
		if (BodyPartEffect.RestoreAmount <= 0.f)
		{
			continue;
		}

		Lines.Add(FText::Format(
			NSLOCTEXT("ProtoProvision", "BodyPartEffectFormat", "{0} {1}"),
			GetBodyPartText(BodyPartEffect.BodyPart),
			MakeSignedEffectAmountText(BodyPartEffect.RestoreAmount)));
	}

	if (EffectDurationSeconds > 0.f && (!HumanEffects.IsEmpty() || !TalentEffects.IsEmpty()))
	{
		Lines.Add(FText::Format(
			NSLOCTEXT("ProtoProvision", "EffectDurationFormat", "Duration {0}s"),
			FText::AsNumber(FMath::Max(1, FMath::CeilToInt(EffectDurationSeconds)))));
	}

	if (!GameplayEffects.IsEmpty())
	{
		Lines.Add(FText::Format(
			NSLOCTEXT("ProtoProvision", "GameplayEffectsFormat", "Gameplay Effects {0}"),
			FText::AsNumber(GameplayEffects.Num())));
	}

	if (MenderType == EProtoProvisionMenderType::Weapon)
	{
		Lines.Add(NSLOCTEXT("ProtoProvision", "WeaponMenderEffect", "Repairs selected weapon to full condition"));
	}
	else if (MenderType == EProtoProvisionMenderType::Armor)
	{
		Lines.Add(NSLOCTEXT("ProtoProvision", "ArmorMenderEffect", "Repairs selected armor to full condition"));
	}
	else if (MenderType == EProtoProvisionMenderType::Addiction)
	{
		Lines.Add(NSLOCTEXT("ProtoProvision", "AddictionMenderEffect", "Cures selected dependency"));
	}
	else if (MenderType == EProtoProvisionMenderType::Body)
	{
		Lines.Add(NSLOCTEXT("ProtoProvision", "BodyMenderEffect", "Uncripples body parts"));
	}

	if (bCanCauseDependency)
	{
		Lines.Add(NSLOCTEXT("ProtoProvision", "CanCauseDependencyEffect", "Can cause dependency"));
	}

	if (Lines.IsEmpty())
	{
		return FText::GetEmpty();
	}

	FString JoinedLines;
	for (const FText& Line : Lines)
	{
		if (!JoinedLines.IsEmpty())
		{
			JoinedLines.Append(TEXT("\n"));
		}
		JoinedLines.Append(Line.ToString());
	}

	return FText::FromString(JoinedLines);
}

TArray<FText> UProtoProvisionData::ValidateData() const
{
	TArray<FText> Warnings = Super::ValidateData();

	if (ProvisionItemType == EProtoProvisionItemType::None)
	{
		Warnings.Add(NSLOCTEXT("ProtoProvisionValidation", "MissingProvisionItemType", "ProvisionItemType is None."));
	}

	if (FMath::IsNearlyZero(HealthDelta)
		&& FMath::IsNearlyZero(HungerDelta)
		&& FMath::IsNearlyZero(ThirstDelta)
		&& FMath::IsNearlyZero(ExhaustionDelta)
		&& HumanEffects.IsEmpty()
		&& TalentEffects.IsEmpty()
		&& FMath::IsNearlyZero(AllBodyPartsRestoreAmount)
		&& BodyPartEffects.IsEmpty()
		&& GameplayEffects.IsEmpty()
		&& MenderType == EProtoProvisionMenderType::None)
	{
		Warnings.Add(NSLOCTEXT("ProtoProvisionValidation", "MissingUseEffect", "Provision has no immediate use effect."));
	}

	if (MenderType != EProtoProvisionMenderType::None && ProvisionItemType != EProtoProvisionItemType::Specialty)
	{
		Warnings.Add(NSLOCTEXT("ProtoProvisionValidation", "MenderNotSpecialty", "Mender provisions should use ProvisionItemType Specialty."));
	}

	if (bCanCauseDependency)
	{
		if (DependencyChance <= 0.f)
		{
			Warnings.Add(NSLOCTEXT("ProtoProvisionValidation", "DependencyChanceZero", "bCanCauseDependency is true but DependencyChance is 0."));
		}

		if (WithdrawalHumanEffects.IsEmpty() && WithdrawalTalentEffects.IsEmpty())
		{
			Warnings.Add(NSLOCTEXT("ProtoProvisionValidation", "MissingWithdrawalEffects", "bCanCauseDependency is true but no withdrawal effects are set."));
		}
	}

	for (int32 Index = 0; Index < HumanEffects.Num(); ++Index)
	{
		if (HumanEffects[Index].ModifierDelta == 0)
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoProvisionValidation", "EmptyHumanEffect", "HumanEffects[{0}] has no ModifierDelta."),
				FText::AsNumber(Index)));
		}
	}

	for (int32 Index = 0; Index < TalentEffects.Num(); ++Index)
	{
		if (!IsValid(TalentEffects[Index].TalentData))
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoProvisionValidation", "MissingTalentEffectData", "TalentEffects[{0}] has no TalentData."),
				FText::AsNumber(Index)));
		}
		if (TalentEffects[Index].ValueDelta == 0)
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoProvisionValidation", "EmptyTalentEffect", "TalentEffects[{0}] has no ValueDelta."),
			FText::AsNumber(Index)));
		}
	}

	for (int32 Index = 0; Index < BodyPartEffects.Num(); ++Index)
	{
		if (BodyPartEffects[Index].RestoreAmount <= 0.f)
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoProvisionValidation", "EmptyBodyPartEffect", "BodyPartEffects[{0}] has no RestoreAmount."),
				FText::AsNumber(Index)));
		}
	}

	for (int32 Index = 0; Index < WithdrawalHumanEffects.Num(); ++Index)
	{
		if (WithdrawalHumanEffects[Index].ModifierDelta == 0)
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoProvisionValidation", "EmptyWithdrawalHumanEffect", "WithdrawalHumanEffects[{0}] has no ModifierDelta."),
				FText::AsNumber(Index)));
		}
	}

	for (int32 Index = 0; Index < WithdrawalTalentEffects.Num(); ++Index)
	{
		if (!IsValid(WithdrawalTalentEffects[Index].TalentData))
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoProvisionValidation", "MissingWithdrawalTalentEffectData", "WithdrawalTalentEffects[{0}] has no TalentData."),
				FText::AsNumber(Index)));
		}
		if (WithdrawalTalentEffects[Index].ValueDelta == 0)
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoProvisionValidation", "EmptyWithdrawalTalentEffect", "WithdrawalTalentEffects[{0}] has no ValueDelta."),
				FText::AsNumber(Index)));
		}
	}

	for (int32 Index = 0; Index < GameplayEffects.Num(); ++Index)
	{
		if (!GameplayEffects[Index])
		{
			Warnings.Add(FText::Format(
				NSLOCTEXT("ProtoProvisionValidation", "MissingGameplayEffect", "GameplayEffects[{0}] is not set."),
				FText::AsNumber(Index)));
		}
	}

	return Warnings;
}
