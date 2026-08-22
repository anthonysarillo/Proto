// Sarillo Creative Co.

#include "UI/PlayerMenu/InfoMenu/ProtoHonorEntry.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Data/World/ProtoTribeData.h"

void UProtoHonorEntry::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(HonorEntryButton))
	{
		HonorEntryButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleHonorEntryButtonClicked);
	}
}

void UProtoHonorEntry::SetHonorEntry(UProtoTribeData* NewTribeData, int32 NewHonor, EProtoHonorStanding NewStanding)
{
	TribeData = NewTribeData;

	if (IsValid(TribeNameText))
	{
		TribeNameText->SetText(IsValid(TribeData) ? TribeData->DisplayName : NSLOCTEXT("ProtoHonorEntry", "MissingTribe", "Missing Tribe"));
	}

	if (IsValid(HonorValueText))
	{
		HonorValueText->SetText(FText::AsNumber(NewHonor));
	}

	if (IsValid(HonorStandingText))
	{
		HonorStandingText->SetText(UProtoHonorComponent::GetStandingText(NewStanding));
	}
}

void UProtoHonorEntry::HandleHonorEntryButtonClicked()
{
	OnHonorEntryClicked.Broadcast(TribeData);
}
