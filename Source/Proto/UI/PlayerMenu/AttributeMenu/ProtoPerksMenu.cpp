// Sarillo Creative Co.

#include "UI/PlayerMenu/AttributeMenu/ProtoPerksMenu.h"

#include "Characters/Player/Components/ProtoPerkComponent.h"
#include "Components/ScrollBox.h"
#include "Components/ScrollBoxSlot.h"
#include "Components/TextBlock.h"
#include "Data/Attributes/ProtoPerkData.h"
#include "Data/Attributes/ProtoTalentData.h"
#include "UI/PlayerMenu/AttributeMenu/ProtoPerkEntry.h"

namespace
{
	FText GetHumanAttributeText(EProtoHumanAttribute HumanAttribute)
	{
		switch (HumanAttribute)
		{
		case EProtoHumanAttribute::Heart:
			return NSLOCTEXT("ProtoPerksMenu", "HumanHeart", "Heart");
		case EProtoHumanAttribute::Utility:
			return NSLOCTEXT("ProtoPerksMenu", "HumanUtility", "Utility");
		case EProtoHumanAttribute::Muscle:
			return NSLOCTEXT("ProtoPerksMenu", "HumanMuscle", "Muscle");
		case EProtoHumanAttribute::Acumen:
			return NSLOCTEXT("ProtoPerksMenu", "HumanAcumen", "Acumen");
		case EProtoHumanAttribute::Nerve:
			return NSLOCTEXT("ProtoPerksMenu", "HumanNerve", "Nerve");
		default:
			return NSLOCTEXT("ProtoPerksMenu", "HumanUnknown", "Human");
		}
	}
}

void UProtoPerksMenu::NativeConstruct()
{
	Super::NativeConstruct();
	RefreshPerks();
}

void UProtoPerksMenu::NativeDestruct()
{
	BindPerkComponent(nullptr);
	Super::NativeDestruct();
}

void UProtoPerksMenu::SetPerkComponent(UProtoPerkComponent* NewPerkComponent)
{
	BindPerkComponent(NewPerkComponent);
	RefreshPerks();
}

void UProtoPerksMenu::RefreshPerks()
{
	if (!IsValid(PerkScrollBox))
	{
		return;
	}

	PerkScrollBox->ClearChildren();
	RefreshAvailablePerkPoints();

	if (!IsValid(PerkComponent) || !PerkEntryClass)
	{
		if (IsValid(PerkDescriptionText))
		{
			PerkDescriptionText->SetText(FText::GetEmpty());
		}
		return;
	}

	for (const FProtoPerkState& PerkState : PerkComponent->GetPerks())
	{
		if (!IsValid(PerkState.PerkData))
		{
			continue;
		}

		UProtoPerkEntry* PerkEntry = CreateWidget<UProtoPerkEntry>(GetOwningPlayer(), PerkEntryClass);
		if (!IsValid(PerkEntry))
		{
			continue;
		}

		const bool bCanPurchase = PerkComponent->CanPurchasePerk(PerkState.PerkData);
		EProtoPerkEntryState EntryState = EProtoPerkEntryState::Locked;
		if (PerkState.PurchasedRank > 0)
		{
			EntryState = EProtoPerkEntryState::Purchased;
		}
		else if (bCanPurchase)
		{
			EntryState = EProtoPerkEntryState::Available;
		}

		PerkEntry->SetPerkEntry(PerkState.PerkData, EntryState, PerkState.PurchasedRank, bCanPurchase, MakeRequirementText(PerkState.PerkData));
		PerkEntry->OnEntryClicked.AddUniqueDynamic(this, &ThisClass::HandlePerkEntryClicked);
		PerkEntry->OnEntryHovered.AddUniqueDynamic(this, &ThisClass::HandlePerkEntryHovered);

		if (UScrollBoxSlot* EntrySlot = Cast<UScrollBoxSlot>(PerkScrollBox->AddChild(PerkEntry)))
		{
			EntrySlot->SetPadding(PerkEntryPadding);
			EntrySlot->SetHorizontalAlignment(PerkEntryHorizontalAlignment);
			EntrySlot->SetVerticalAlignment(PerkEntryVerticalAlignment);
		}
	}
}

void UProtoPerksMenu::HandlePerksChanged()
{
	RefreshPerks();
}

void UProtoPerksMenu::HandlePerkPointsChanged(int32 AvailablePerkPoints)
{
	RefreshAvailablePerkPoints();
}

void UProtoPerksMenu::HandlePerkEntryClicked(UProtoPerkData* PerkData)
{
	if (!IsValid(PerkComponent) || !IsValid(PerkData))
	{
		return;
	}

	if (!PerkComponent->CanPurchasePerk(PerkData))
	{
		HandlePerkEntryHovered(PerkData);
		return;
	}

	if (PerkComponent->PurchasePerk(PerkData))
	{
		HandlePerkEntryHovered(PerkData);
		if (PerkData->GameplayModifierPerRank.HumanAttributePointsGranted > 0)
		{
			OnHumanAttributePointGranted.Broadcast();
		}
	}
}

void UProtoPerksMenu::HandlePerkEntryHovered(UProtoPerkData* PerkData)
{
	if (IsValid(PerkDescriptionText))
	{
		PerkDescriptionText->SetText(IsValid(PerkData) ? PerkData->Description : FText::GetEmpty());
	}
}

void UProtoPerksMenu::BindPerkComponent(UProtoPerkComponent* NewPerkComponent)
{
	if (PerkComponent == NewPerkComponent)
	{
		return;
	}

	if (IsValid(PerkComponent))
	{
		PerkComponent->OnPerksChanged.RemoveDynamic(this, &ThisClass::HandlePerksChanged);
		PerkComponent->OnPerkPointsChanged.RemoveDynamic(this, &ThisClass::HandlePerkPointsChanged);
	}

	PerkComponent = NewPerkComponent;

	if (IsValid(PerkComponent))
	{
		PerkComponent->OnPerksChanged.AddUniqueDynamic(this, &ThisClass::HandlePerksChanged);
		PerkComponent->OnPerkPointsChanged.AddUniqueDynamic(this, &ThisClass::HandlePerkPointsChanged);
	}
}

void UProtoPerksMenu::RefreshAvailablePerkPoints()
{
	if (IsValid(AvailablePerkPointsText))
	{
		const int32 AvailablePoints = IsValid(PerkComponent) ? PerkComponent->GetAvailablePerkPoints() : 0;
		AvailablePerkPointsText->SetText(FText::Format(
			NSLOCTEXT("ProtoPerksMenu", "AvailablePointsFormat", "Perk Points: {0}"),
			FText::AsNumber(AvailablePoints)));
	}
}

FText UProtoPerksMenu::MakeRequirementText(const UProtoPerkData* PerkData) const
{
	if (!IsValid(PerkData))
	{
		return FText::GetEmpty();
	}

	TArray<FText> Requirements;
	if (PerkData->RequiredPlayerLevel > 1)
	{
		Requirements.Add(FText::Format(
			NSLOCTEXT("ProtoPerksMenu", "LevelRequirementFormat", "Level {0}"),
			FText::AsNumber(PerkData->RequiredPlayerLevel)));
	}

	for (const FProtoPerkHumanRequirement& HumanRequirement : PerkData->HumanRequirements)
	{
		if (!HumanRequirement.bRequiresHumanAttribute)
		{
			continue;
		}

		Requirements.Add(FText::Format(
			NSLOCTEXT("ProtoPerksMenu", "HumanRequirementFormat", "{0} {1}"),
			GetHumanAttributeText(HumanRequirement.HumanAttribute),
			FText::AsNumber(HumanRequirement.RequiredValue)));
	}

	for (const FProtoPerkTalentRequirement& TalentRequirement : PerkData->TalentRequirements)
	{
		if (TalentRequirement.RequiredValue <= 0 || !IsValid(TalentRequirement.TalentData))
		{
			continue;
		}

		Requirements.Add(FText::Format(
			NSLOCTEXT("ProtoPerksMenu", "TalentRequirementFormat", "{0} {1}"),
			TalentRequirement.TalentData->DisplayName,
			FText::AsNumber(TalentRequirement.RequiredValue)));
	}

	if (Requirements.IsEmpty())
	{
		return FText::GetEmpty();
	}

	FString RequirementString;
	for (int32 Index = 0; Index < Requirements.Num(); ++Index)
	{
		if (Index > 0)
		{
			RequirementString += TEXT(" / ");
		}
		RequirementString += Requirements[Index].ToString();
	}

	return FText::FromString(RequirementString);
}
