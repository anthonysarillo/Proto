// Sarillo Creative Co.

#include "UI/PlayerMenu/AttributeMenu/ProtoHumanMenu.h"

#include "Characters/Player/Components/ProtoPerkComponent.h"
#include "Components/TextBlock.h"
#include "UI/PlayerMenu/AttributeMenu/ProtoHumanAttributeEntry.h"

void UProtoHumanMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(HeartEntry))
	{
		HeartEntry->OnEntryHovered.AddUniqueDynamic(this, &ThisClass::HandleHumanAttributeHovered);
		HeartEntry->OnPlusClicked.AddUniqueDynamic(this, &ThisClass::HandleHumanAttributePlusClicked);
	}
	if (IsValid(UtilityEntry))
	{
		UtilityEntry->OnEntryHovered.AddUniqueDynamic(this, &ThisClass::HandleHumanAttributeHovered);
		UtilityEntry->OnPlusClicked.AddUniqueDynamic(this, &ThisClass::HandleHumanAttributePlusClicked);
	}
	if (IsValid(MuscleEntry))
	{
		MuscleEntry->OnEntryHovered.AddUniqueDynamic(this, &ThisClass::HandleHumanAttributeHovered);
		MuscleEntry->OnPlusClicked.AddUniqueDynamic(this, &ThisClass::HandleHumanAttributePlusClicked);
	}
	if (IsValid(AcumenEntry))
	{
		AcumenEntry->OnEntryHovered.AddUniqueDynamic(this, &ThisClass::HandleHumanAttributeHovered);
		AcumenEntry->OnPlusClicked.AddUniqueDynamic(this, &ThisClass::HandleHumanAttributePlusClicked);
	}
	if (IsValid(NerveEntry))
	{
		NerveEntry->OnEntryHovered.AddUniqueDynamic(this, &ThisClass::HandleHumanAttributeHovered);
		NerveEntry->OnPlusClicked.AddUniqueDynamic(this, &ThisClass::HandleHumanAttributePlusClicked);
	}
}

void UProtoHumanMenu::NativeConstruct()
{
	Super::NativeConstruct();
	RefreshHumanEntries();
	HandleHumanAttributeHovered(EProtoHumanAttribute::Heart);
}

void UProtoHumanMenu::NativeDestruct()
{
	BindHumanComponent(nullptr);
	BindPerkComponent(nullptr);
	Super::NativeDestruct();
}

void UProtoHumanMenu::SetHumanComponent(UProtoHumanComponent* NewHumanComponent)
{
	BindHumanComponent(NewHumanComponent);
	RefreshHumanEntries();
}

void UProtoHumanMenu::SetPerkComponent(UProtoPerkComponent* NewPerkComponent)
{
	BindPerkComponent(NewPerkComponent);
	RefreshHumanEntries();
}

void UProtoHumanMenu::HandleHumanAttributesChanged()
{
	RefreshHumanEntries();
}

void UProtoHumanMenu::HandleHumanAttributeHovered(EProtoHumanAttribute HumanAttribute)
{
	if (IsValid(AttributeDescriptionText))
	{
		AttributeDescriptionText->SetText(GetDescriptionForAttribute(HumanAttribute));
	}
}

void UProtoHumanMenu::HandleHumanAttributePlusClicked(EProtoHumanAttribute HumanAttribute)
{
	if (IsValid(PerkComponent) && PerkComponent->SpendHumanAttributePoint(HumanAttribute))
	{
		RefreshHumanEntries();
		HandleHumanAttributeHovered(HumanAttribute);
	}
}

void UProtoHumanMenu::HandleHumanAttributePointsChanged(int32 AvailableHumanAttributePoints)
{
	(void)AvailableHumanAttributePoints;
	RefreshHumanEntries();
}

void UProtoHumanMenu::BindHumanComponent(UProtoHumanComponent* NewHumanComponent)
{
	if (HumanComponent == NewHumanComponent)
	{
		return;
	}

	if (IsValid(HumanComponent))
	{
		HumanComponent->OnHumanAttributesChanged.RemoveDynamic(this, &ThisClass::HandleHumanAttributesChanged);
	}

	HumanComponent = NewHumanComponent;

	if (IsValid(HumanComponent))
	{
		HumanComponent->OnHumanAttributesChanged.AddUniqueDynamic(this, &ThisClass::HandleHumanAttributesChanged);
	}
}

void UProtoHumanMenu::BindPerkComponent(UProtoPerkComponent* NewPerkComponent)
{
	if (PerkComponent == NewPerkComponent)
	{
		return;
	}

	if (IsValid(PerkComponent))
	{
		PerkComponent->OnHumanAttributePointsChanged.RemoveDynamic(this, &ThisClass::HandleHumanAttributePointsChanged);
	}

	PerkComponent = NewPerkComponent;

	if (IsValid(PerkComponent))
	{
		PerkComponent->OnHumanAttributePointsChanged.AddUniqueDynamic(this, &ThisClass::HandleHumanAttributePointsChanged);
	}
}

void UProtoHumanMenu::RefreshHumanEntries()
{
	RefreshHumanEntry(HeartEntry, EProtoHumanAttribute::Heart, NSLOCTEXT("ProtoHumanMenu", "HeartName", "Heart"));
	RefreshHumanEntry(UtilityEntry, EProtoHumanAttribute::Utility, NSLOCTEXT("ProtoHumanMenu", "UtilityName", "Utility"));
	RefreshHumanEntry(MuscleEntry, EProtoHumanAttribute::Muscle, NSLOCTEXT("ProtoHumanMenu", "MuscleName", "Muscle"));
	RefreshHumanEntry(AcumenEntry, EProtoHumanAttribute::Acumen, NSLOCTEXT("ProtoHumanMenu", "AcumenName", "Acumen"));
	RefreshHumanEntry(NerveEntry, EProtoHumanAttribute::Nerve, NSLOCTEXT("ProtoHumanMenu", "NerveName", "Nerve"));
}

void UProtoHumanMenu::RefreshHumanEntry(UProtoHumanAttributeEntry* Entry, EProtoHumanAttribute HumanAttribute, const FText& DisplayName)
{
	if (!IsValid(Entry))
	{
		return;
	}

	const int32 EffectiveValue = IsValid(HumanComponent) ? HumanComponent->GetEffectiveValue(HumanAttribute) : 5;
	const int32 Modifier = IsValid(HumanComponent) ? HumanComponent->GetModifier(HumanAttribute) : 0;
	const bool bCanIncrease = IsValid(PerkComponent)
		&& PerkComponent->GetAvailableHumanAttributePoints() > 0
		&& IsValid(HumanComponent)
		&& HumanComponent->GetBaseValue(HumanAttribute) < 10;
	Entry->SetHumanAttribute(HumanAttribute, DisplayName, EffectiveValue, Modifier, bCanIncrease);
}

FText UProtoHumanMenu::GetDescriptionForAttribute(EProtoHumanAttribute HumanAttribute) const
{
	switch (HumanAttribute)
	{
	case EProtoHumanAttribute::Heart:
		return HeartDescription;
	case EProtoHumanAttribute::Utility:
		return UtilityDescription;
	case EProtoHumanAttribute::Muscle:
		return MuscleDescription;
	case EProtoHumanAttribute::Acumen:
		return AcumenDescription;
	case EProtoHumanAttribute::Nerve:
		return NerveDescription;
	default:
		return FText::GetEmpty();
	}
}
