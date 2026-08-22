// Sarillo Creative Co.

#include "UI/PlayerMenu/AttributeMenu/ProtoHumanMenu.h"

#include "Components/TextBlock.h"
#include "UI/PlayerMenu/AttributeMenu/ProtoHumanAttributeEntry.h"

void UProtoHumanMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(HeartEntry))
	{
		HeartEntry->OnEntryHovered.AddUniqueDynamic(this, &ThisClass::HandleHumanAttributeHovered);
	}
	if (IsValid(UtilityEntry))
	{
		UtilityEntry->OnEntryHovered.AddUniqueDynamic(this, &ThisClass::HandleHumanAttributeHovered);
	}
	if (IsValid(MuscleEntry))
	{
		MuscleEntry->OnEntryHovered.AddUniqueDynamic(this, &ThisClass::HandleHumanAttributeHovered);
	}
	if (IsValid(AcumenEntry))
	{
		AcumenEntry->OnEntryHovered.AddUniqueDynamic(this, &ThisClass::HandleHumanAttributeHovered);
	}
	if (IsValid(NerveEntry))
	{
		NerveEntry->OnEntryHovered.AddUniqueDynamic(this, &ThisClass::HandleHumanAttributeHovered);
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
	Super::NativeDestruct();
}

void UProtoHumanMenu::SetHumanComponent(UProtoHumanComponent* NewHumanComponent)
{
	BindHumanComponent(NewHumanComponent);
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
	Entry->SetHumanAttribute(HumanAttribute, DisplayName, EffectiveValue, Modifier);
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
