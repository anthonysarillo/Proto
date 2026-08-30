// Sarillo Creative Co.

#include "UI/PlayerMenu/AttributeMenu/ProtoActiveEffectEntry.h"

#include "Components/TextBlock.h"
#include "Data/Items/ProtoProvisionData.h"
#include "Input/Events.h"

FReply UProtoActiveEffectEntry::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (InMouseEvent.GetEffectingButton() == EKeys::RightMouseButton && IsValid(DependencyProvisionData))
	{
		OnDependencyRightClicked.Broadcast(DependencyProvisionData);
		return FReply::Handled();
	}

	return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}

void UProtoActiveEffectEntry::SetActiveEffectText(const FText& EffectName, const FText& DurationText)
{
	if (IsValid(EffectNameText))
	{
		EffectNameText->SetText(EffectName);
	}

	if (IsValid(EffectDurationText))
	{
		EffectDurationText->SetText(DurationText);
	}
}

void UProtoActiveEffectEntry::SetDependencyProvisionData(UProtoProvisionData* NewDependencyProvisionData)
{
	DependencyProvisionData = NewDependencyProvisionData;
}
