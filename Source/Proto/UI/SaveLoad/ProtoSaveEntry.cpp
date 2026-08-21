// Sarillo Creative Co.

#include "UI/SaveLoad/ProtoSaveEntry.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Input/Events.h"
#include "InputCoreTypes.h"

void UProtoSaveEntry::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(SaveEntryButton))
	{
		SaveEntryButton->IsFocusable = false;
		SaveEntryButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleSaveEntryButtonClicked);
	}
}

FReply UProtoSaveEntry::NativeOnMouseButtonDown(const FGeometry& InGeometry, const FPointerEvent& InMouseEvent)
{
	if (InMouseEvent.GetEffectingButton() == EKeys::RightMouseButton)
	{
		OnSaveEntryRightClicked.Broadcast(SaveMetadata);
		return FReply::Handled();
	}

	return Super::NativeOnMouseButtonDown(InGeometry, InMouseEvent);
}

void UProtoSaveEntry::SetSaveMetadata(const FProtoSaveMetadata& NewSaveMetadata)
{
	SaveMetadata = NewSaveMetadata;

	if (IsValid(SaveTypeText))
	{
		SaveTypeText->SetText(GetSlotTypeText());
	}

	if (IsValid(SaveNameText))
	{
		SaveNameText->SetText(GetSaveNameText());
	}

	if (IsValid(SaveDetailText))
	{
		SaveDetailText->SetText(GetSaveDetailText());
	}
}

void UProtoSaveEntry::HandleSaveEntryButtonClicked()
{
	OnSaveEntrySelected.Broadcast(SaveMetadata);
}

FText UProtoSaveEntry::GetSlotTypeText() const
{
	switch (SaveMetadata.SlotType)
	{
	case EProtoSaveSlotType::Quick:
		return NSLOCTEXT("ProtoSave", "SaveEntryQuick", "Quick");
	case EProtoSaveSlotType::Auto:
		return FText::Format(NSLOCTEXT("ProtoSave", "SaveEntryAuto", "Auto {0}"), FText::AsNumber(SaveMetadata.SaveIndex + 1));
	case EProtoSaveSlotType::Manual:
	default:
		return FText::Format(NSLOCTEXT("ProtoSave", "SaveEntryManual", "#{0}"), FText::AsNumber(SaveMetadata.SaveIndex));
	}
}

FText UProtoSaveEntry::GetSaveNameText() const
{
	return FText::Format(
		NSLOCTEXT("ProtoSave", "SaveEntryNameFormat", "{0} - {1}"),
		FText::FromString(SaveMetadata.CharacterName),
		FText::FromName(SaveMetadata.MapName));
}

FText UProtoSaveEntry::GetSaveDetailText() const
{
	const FString SaveDateText = SaveMetadata.RealSaveTime.ToString(*SaveDateFormat);
	return FText::FromString(SaveDateText);
}
