// Sarillo Creative Co.

#include "UI/PlayerMenu/AttributeMenu/ProtoTalentsMenu.h"

#include "Characters/Player/Components/ProtoTalentComponent.h"
#include "Components/ScrollBox.h"
#include "Components/ScrollBoxSlot.h"
#include "Components/TextBlock.h"
#include "Data/Attributes/ProtoTalentData.h"
#include "UI/PlayerMenu/AttributeMenu/ProtoTalentEntry.h"

void UProtoTalentsMenu::NativeConstruct()
{
	Super::NativeConstruct();
	RefreshTalents();
}

void UProtoTalentsMenu::NativeDestruct()
{
	BindTalentComponent(nullptr);
	Super::NativeDestruct();
}

void UProtoTalentsMenu::SetTalentComponent(UProtoTalentComponent* NewTalentComponent)
{
	BindTalentComponent(NewTalentComponent);
	RefreshTalents();
}

void UProtoTalentsMenu::RefreshTalents()
{
	if (!IsValid(TalentScrollBox))
	{
		return;
	}

	TalentScrollBox->ClearChildren();
	RefreshAvailableTalentPoints();

	if (!IsValid(TalentComponent) || !TalentEntryClass)
	{
		if (IsValid(TalentDescriptionText))
		{
			TalentDescriptionText->SetText(FText::GetEmpty());
		}
		return;
	}

	const bool bCanSpendPoints = TalentComponent->GetAvailableTalentPoints() > 0;
	for (const FProtoTalentValue& TalentValue : TalentComponent->GetTalents())
	{
		if (!IsValid(TalentValue.TalentData))
		{
			continue;
		}

		UProtoTalentEntry* TalentEntry = CreateWidget<UProtoTalentEntry>(GetOwningPlayer(), TalentEntryClass);
		if (!IsValid(TalentEntry))
		{
			continue;
		}

		TalentEntry->SetTalentEntry(TalentValue.TalentData, TalentValue.Value, bCanSpendPoints);
		TalentEntry->OnEntryHovered.AddUniqueDynamic(this, &ThisClass::HandleTalentEntryHovered);
		TalentEntry->OnPlusClicked.AddUniqueDynamic(this, &ThisClass::HandleTalentEntryPlusClicked);
		TalentEntry->OnMinusClicked.AddUniqueDynamic(this, &ThisClass::HandleTalentEntryMinusClicked);

		if (UScrollBoxSlot* EntrySlot = Cast<UScrollBoxSlot>(TalentScrollBox->AddChild(TalentEntry)))
		{
			EntrySlot->SetPadding(TalentEntryPadding);
			EntrySlot->SetHorizontalAlignment(TalentEntryHorizontalAlignment);
			EntrySlot->SetVerticalAlignment(TalentEntryVerticalAlignment);
		}
	}
}

void UProtoTalentsMenu::HandleTalentsChanged()
{
	RefreshTalents();
}

void UProtoTalentsMenu::HandleTalentPointsChanged(int32 AvailableTalentPoints)
{
	RefreshAvailableTalentPoints();
}

void UProtoTalentsMenu::HandleTalentEntryHovered(UProtoTalentData* TalentData)
{
	if (IsValid(TalentDescriptionText))
	{
		TalentDescriptionText->SetText(IsValid(TalentData) ? TalentData->Description : FText::GetEmpty());
	}
}

void UProtoTalentsMenu::HandleTalentEntryPlusClicked(UProtoTalentData* TalentData)
{
	if (IsValid(TalentComponent) && TalentComponent->SpendTalentPoint(TalentData))
	{
		HandleTalentEntryHovered(TalentData);
	}
}

void UProtoTalentsMenu::HandleTalentEntryMinusClicked(UProtoTalentData* TalentData)
{
	if (IsValid(TalentComponent) && TalentComponent->RefundTalentPoint(TalentData))
	{
		HandleTalentEntryHovered(TalentData);
	}
}

void UProtoTalentsMenu::BindTalentComponent(UProtoTalentComponent* NewTalentComponent)
{
	if (TalentComponent == NewTalentComponent)
	{
		return;
	}

	if (IsValid(TalentComponent))
	{
		TalentComponent->OnTalentsChanged.RemoveDynamic(this, &ThisClass::HandleTalentsChanged);
		TalentComponent->OnTalentPointsChanged.RemoveDynamic(this, &ThisClass::HandleTalentPointsChanged);
	}

	TalentComponent = NewTalentComponent;

	if (IsValid(TalentComponent))
	{
		TalentComponent->OnTalentsChanged.AddUniqueDynamic(this, &ThisClass::HandleTalentsChanged);
		TalentComponent->OnTalentPointsChanged.AddUniqueDynamic(this, &ThisClass::HandleTalentPointsChanged);
	}
}

void UProtoTalentsMenu::RefreshAvailableTalentPoints()
{
	if (IsValid(AvailableTalentPointsText))
	{
		const int32 AvailablePoints = IsValid(TalentComponent) ? TalentComponent->GetAvailableTalentPoints() : 0;
		AvailableTalentPointsText->SetText(FText::Format(
			NSLOCTEXT("ProtoTalentsMenu", "AvailablePointsFormat", "Talent Points: {0}"),
			FText::AsNumber(AvailablePoints)));
	}
}
