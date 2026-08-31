// Sarillo Creative Co.

#include "UI/PlayerMenu/AttributeMenu/ProtoTalentsMenu.h"

#include "Characters/Player/Components/ProtoTalentComponent.h"
#include "Components/ScrollBox.h"
#include "Components/ScrollBoxSlot.h"
#include "Components/TextBlock.h"
#include "Data/Attributes/ProtoTalentData.h"
#include "UI/Popups/ProtoConfirmationPopup.h"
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

	const bool bShowPointButtons = PendingAvailableTalentPoints > 0
		|| PendingAvailableSpecializedTalentPicks > 0
		|| !PendingTalentDeltas.IsEmpty();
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

		const int32 PendingDelta = GetPendingDelta(TalentValue.TalentData);
		const int32 DisplayedValue = GetDisplayedTalentValue(TalentValue);
		const bool bCanIncrease = (PendingAvailableTalentPoints > 0 || PendingAvailableSpecializedTalentPicks > 0) && DisplayedValue < 100;
		const bool bCanDecrease = PendingDelta > 0;
		TalentEntry->SetTalentEntry(
			TalentValue.TalentData,
			DisplayedValue,
			TalentComponent->GetTalentModifier(TalentValue.TalentData),
			bShowPointButtons,
			bCanIncrease,
			bCanDecrease);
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
	if (!bApplyingPendingTalentChanges)
	{
		ResetPendingTalentChanges();
	}
	RefreshTalents();
}

void UProtoTalentsMenu::HandleTalentPointsChanged(int32 AvailableTalentPoints)
{
	if (!bApplyingPendingTalentChanges)
	{
		PendingAvailableTalentPoints = AvailableTalentPoints;
	}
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
	if (!IsValid(TalentComponent) || !IsValid(TalentData) || (PendingAvailableTalentPoints <= 0 && PendingAvailableSpecializedTalentPicks <= 0))
	{
		return;
	}

	const int32 CurrentValue = TalentComponent->GetTalentValue(TalentData);
	const int32 PendingDelta = GetPendingDelta(TalentData);
	if (CurrentValue + PendingDelta >= 100)
	{
		return;
	}

	if (PendingAvailableTalentPoints <= 0 && PendingAvailableSpecializedTalentPicks > 0)
	{
		if (TalentComponent->SpecializeTalent(TalentData))
		{
			HandleTalentEntryHovered(TalentData);
			ResetPendingTalentChanges();
			RefreshTalents();
		}
		return;
	}

	PendingTalentDeltas.FindOrAdd(TalentData) = PendingDelta + 1;
	--PendingAvailableTalentPoints;
	HandleTalentEntryHovered(TalentData);
	RefreshTalents();

	if (PendingAvailableTalentPoints <= 0)
	{
		ShowAcceptTalentChangesPopup();
	}
}

void UProtoTalentsMenu::HandleTalentEntryMinusClicked(UProtoTalentData* TalentData)
{
	if (!IsValid(TalentComponent) || !IsValid(TalentData))
	{
		return;
	}

	const int32 PendingDelta = GetPendingDelta(TalentData);
	if (PendingDelta <= 0)
	{
		return;
	}

	if (PendingDelta == 1)
	{
		PendingTalentDeltas.Remove(TalentData);
	}
	else
	{
		PendingTalentDeltas.FindOrAdd(TalentData) = PendingDelta - 1;
	}

	++PendingAvailableTalentPoints;
	HandleTalentEntryHovered(TalentData);
	RefreshTalents();
}

void UProtoTalentsMenu::HandleAcceptTalentChangesConfirmed()
{
	if (!IsValid(TalentComponent))
	{
		ResetPendingTalentChanges();
		RefreshTalents();
		return;
	}

	bApplyingPendingTalentChanges = true;
	for (const TPair<UProtoTalentData*, int32>& PendingTalentDelta : PendingTalentDeltas)
	{
		UProtoTalentData* TalentData = PendingTalentDelta.Key;
		for (int32 PointIndex = 0; PointIndex < PendingTalentDelta.Value; ++PointIndex)
		{
			TalentComponent->SpendTalentPoint(TalentData);
		}
	}
	bApplyingPendingTalentChanges = false;

	ResetPendingTalentChanges();
	RefreshTalents();
	OnTalentChangesAccepted.Broadcast();
}

void UProtoTalentsMenu::HandleAcceptTalentChangesCanceled()
{
	ResetPendingTalentChanges();
	RefreshTalents();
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

	ResetPendingTalentChanges();
}

void UProtoTalentsMenu::RefreshAvailableTalentPoints()
{
	if (IsValid(AvailableTalentPointsText))
	{
		AvailableTalentPointsText->SetText(PendingAvailableSpecializedTalentPicks > 0
			? FText::Format(
				NSLOCTEXT("ProtoTalentsMenu", "AvailableSpecializedPointsFormat", "Talent Points: {0}  Specialize: {1}"),
				FText::AsNumber(PendingAvailableTalentPoints),
				FText::AsNumber(PendingAvailableSpecializedTalentPicks))
			: FText::Format(
				NSLOCTEXT("ProtoTalentsMenu", "AvailablePointsFormat", "Talent Points: {0}"),
				FText::AsNumber(PendingAvailableTalentPoints)));
	}
}

void UProtoTalentsMenu::ResetPendingTalentChanges()
{
	PendingTalentDeltas.Reset();
	PendingAvailableTalentPoints = IsValid(TalentComponent) ? TalentComponent->GetAvailableTalentPoints() : 0;
	PendingAvailableSpecializedTalentPicks = IsValid(TalentComponent) ? TalentComponent->GetAvailableSpecializedTalentPicks() : 0;
}

void UProtoTalentsMenu::ShowAcceptTalentChangesPopup()
{
	if (!ConfirmationPopupClass)
	{
		HandleAcceptTalentChangesConfirmed();
		return;
	}

	UProtoConfirmationPopup* ConfirmationPopup = CreateWidget<UProtoConfirmationPopup>(GetOwningPlayer(), ConfirmationPopupClass);
	if (!IsValid(ConfirmationPopup))
	{
		return;
	}

	ConfirmationPopup->ConfigurePopup(AcceptTalentChangesMessage, ConfirmText, CancelText);
	ConfirmationPopup->OnConfirmed.AddUniqueDynamic(this, &ThisClass::HandleAcceptTalentChangesConfirmed);
	ConfirmationPopup->OnCanceled.AddUniqueDynamic(this, &ThisClass::HandleAcceptTalentChangesCanceled);
	ConfirmationPopup->AddToViewport(100);
}

int32 UProtoTalentsMenu::GetPendingDelta(UProtoTalentData* TalentData) const
{
	const int32* PendingDelta = PendingTalentDeltas.Find(TalentData);
	return PendingDelta ? *PendingDelta : 0;
}

int32 UProtoTalentsMenu::GetDisplayedTalentValue(const FProtoTalentValue& TalentValue) const
{
	if (!IsValid(TalentComponent) || !IsValid(TalentValue.TalentData))
	{
		return 0;
	}

	return FMath::Clamp(TalentComponent->GetTalentValue(TalentValue.TalentData) + GetPendingDelta(TalentValue.TalentData), 0, 100);
}
