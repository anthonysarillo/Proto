// Sarillo Creative Co.

#include "UI/PlayerMenu/AttributeMenu/ProtoChallengesMenu.h"

#include "Characters/Player/Components/ProtoChallengeComponent.h"
#include "Components/ScrollBox.h"
#include "Components/ScrollBoxSlot.h"
#include "Components/TextBlock.h"
#include "Data/Attributes/ProtoChallengeData.h"
#include "UI/PlayerMenu/AttributeMenu/ProtoChallengeEntry.h"

void UProtoChallengesMenu::NativeConstruct()
{
	Super::NativeConstruct();
	RefreshChallenges();
}

void UProtoChallengesMenu::NativeDestruct()
{
	BindChallengeComponent(nullptr);
	Super::NativeDestruct();
}

void UProtoChallengesMenu::SetChallengeComponent(UProtoChallengeComponent* NewChallengeComponent)
{
	BindChallengeComponent(NewChallengeComponent);
	RefreshChallenges();
}

void UProtoChallengesMenu::RefreshChallenges()
{
	if (!IsValid(ChallengeScrollBox))
	{
		return;
	}

	ChallengeScrollBox->ClearChildren();

	if (!IsValid(ChallengeComponent) || !ChallengeEntryClass)
	{
		if (IsValid(ChallengeDescriptionText))
		{
			ChallengeDescriptionText->SetText(FText::GetEmpty());
		}
		return;
	}

	for (const FProtoChallengeState& ChallengeState : ChallengeComponent->GetChallenges())
	{
		if (!IsValid(ChallengeState.ChallengeData))
		{
			continue;
		}

		UProtoChallengeEntry* ChallengeEntry = CreateWidget<UProtoChallengeEntry>(GetOwningPlayer(), ChallengeEntryClass);
		if (!IsValid(ChallengeEntry))
		{
			continue;
		}

		ChallengeEntry->SetChallengeEntry(ChallengeState.ChallengeData, ChallengeState.CurrentAmount, ChallengeState.CompletedRank);
		ChallengeEntry->OnEntryHovered.AddUniqueDynamic(this, &ThisClass::HandleChallengeEntryHovered);

		if (UScrollBoxSlot* EntrySlot = Cast<UScrollBoxSlot>(ChallengeScrollBox->AddChild(ChallengeEntry)))
		{
			EntrySlot->SetPadding(ChallengeEntryPadding);
			EntrySlot->SetHorizontalAlignment(ChallengeEntryHorizontalAlignment);
			EntrySlot->SetVerticalAlignment(ChallengeEntryVerticalAlignment);
		}
	}
}

void UProtoChallengesMenu::HandleChallengesChanged()
{
	RefreshChallenges();
}

void UProtoChallengesMenu::HandleChallengeEntryHovered(UProtoChallengeData* ChallengeData)
{
	if (IsValid(ChallengeDescriptionText))
	{
		ChallengeDescriptionText->SetText(IsValid(ChallengeData) ? ChallengeData->Description : FText::GetEmpty());
	}
}

void UProtoChallengesMenu::BindChallengeComponent(UProtoChallengeComponent* NewChallengeComponent)
{
	if (ChallengeComponent == NewChallengeComponent)
	{
		return;
	}

	if (IsValid(ChallengeComponent))
	{
		ChallengeComponent->OnChallengesChanged.RemoveDynamic(this, &ThisClass::HandleChallengesChanged);
	}

	ChallengeComponent = NewChallengeComponent;

	if (IsValid(ChallengeComponent))
	{
		ChallengeComponent->OnChallengesChanged.AddUniqueDynamic(this, &ThisClass::HandleChallengesChanged);
	}
}
