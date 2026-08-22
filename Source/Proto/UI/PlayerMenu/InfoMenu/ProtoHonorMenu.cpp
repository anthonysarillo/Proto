// Sarillo Creative Co.

#include "UI/PlayerMenu/InfoMenu/ProtoHonorMenu.h"

#include "Characters/Player/Components/ProtoHonorComponent.h"
#include "Components/ScrollBox.h"
#include "Components/ScrollBoxSlot.h"
#include "Components/TextBlock.h"
#include "Data/World/ProtoTribeData.h"
#include "UI/PlayerMenu/InfoMenu/ProtoHonorEntry.h"

void UProtoHonorMenu::NativeDestruct()
{
	BindHonorComponent(nullptr);
	Super::NativeDestruct();
}

void UProtoHonorMenu::SetHonorComponent(UProtoHonorComponent* NewHonorComponent)
{
	BindHonorComponent(NewHonorComponent);
	RefreshHonor();
}

void UProtoHonorMenu::RefreshHonor()
{
	if (IsValid(HonorScrollBox))
	{
		HonorScrollBox->ClearChildren();
	}

	if (!IsValid(HonorComponent) || !HonorEntryClass)
	{
		ClearSelectedTribe();
		return;
	}

	for (const FProtoTribeHonorState& HonorState : HonorComponent->GetTribeHonors())
	{
		if (!IsValid(HonorState.TribeData))
		{
			continue;
		}

		UProtoHonorEntry* HonorEntry = CreateWidget<UProtoHonorEntry>(GetOwningPlayer(), HonorEntryClass);
		if (!IsValid(HonorEntry))
		{
			continue;
		}

		HonorEntry->SetHonorEntry(HonorState.TribeData, HonorState.Honor, UProtoHonorComponent::GetStandingForHonor(HonorState.Honor));
		HonorEntry->OnHonorEntryClicked.AddUniqueDynamic(this, &ThisClass::HandleHonorEntryClicked);

		if (IsValid(HonorScrollBox))
		{
			UScrollBoxSlot* EntrySlot = Cast<UScrollBoxSlot>(HonorScrollBox->AddChild(HonorEntry));
			if (IsValid(EntrySlot))
			{
				EntrySlot->SetPadding(HonorEntryPadding);
			}
		}
	}

	if (!IsValid(SelectedTribeData) && HonorComponent->GetTribeHonors().Num() > 0)
	{
		SetSelectedTribe(HonorComponent->GetTribeHonors()[0].TribeData);
	}
	else
	{
		RefreshSelectedTribeInfo();
	}
}

void UProtoHonorMenu::HandleHonorChanged()
{
	RefreshHonor();
}

void UProtoHonorMenu::HandleHonorEntryClicked(UProtoTribeData* TribeData)
{
	SetSelectedTribe(TribeData);
}

void UProtoHonorMenu::BindHonorComponent(UProtoHonorComponent* NewHonorComponent)
{
	if (HonorComponent == NewHonorComponent)
	{
		return;
	}

	if (IsValid(HonorComponent))
	{
		HonorComponent->OnHonorChanged.RemoveDynamic(this, &ThisClass::HandleHonorChanged);
	}

	HonorComponent = NewHonorComponent;

	if (IsValid(HonorComponent))
	{
		HonorComponent->OnHonorChanged.AddUniqueDynamic(this, &ThisClass::HandleHonorChanged);
	}
}

void UProtoHonorMenu::SetSelectedTribe(UProtoTribeData* TribeData)
{
	SelectedTribeData = TribeData;
	RefreshSelectedTribeInfo();
}

void UProtoHonorMenu::ClearSelectedTribe()
{
	SelectedTribeData = nullptr;
	RefreshSelectedTribeInfo();
}

void UProtoHonorMenu::RefreshSelectedTribeInfo()
{
	const int32 Honor = IsValid(HonorComponent) && IsValid(SelectedTribeData)
		? HonorComponent->GetHonorForTribe(SelectedTribeData)
		: 0;

	if (IsValid(SelectedTribeNameText))
	{
		SelectedTribeNameText->SetText(IsValid(SelectedTribeData) ? SelectedTribeData->DisplayName : FText::GetEmpty());
	}

	if (IsValid(SelectedHonorText))
	{
		const EProtoHonorStanding Standing = UProtoHonorComponent::GetStandingForHonor(Honor);
		SelectedHonorText->SetText(IsValid(SelectedTribeData)
			? FText::Format(NSLOCTEXT("ProtoHonorMenu", "SelectedHonorFormat", "{0} ({1})"), FText::AsNumber(Honor), UProtoHonorComponent::GetStandingText(Standing))
			: FText::GetEmpty());
	}

	if (IsValid(SelectedHonorDescriptionText))
	{
		SelectedHonorDescriptionText->SetText(IsValid(SelectedTribeData) ? SelectedTribeData->Description : FText::GetEmpty());
	}
}
