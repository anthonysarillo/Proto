// Sarillo Creative Co.

#include "UI/SaveLoad/ProtoSaveEntry.h"

#include "Components/Button.h"
#include "Components/Image.h"
#include "Components/TextBlock.h"
#include "Input/Events.h"
#include "InputCoreTypes.h"
#include "Engine/Texture2D.h"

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

	if (IsValid(SaveScreenshotImage))
	{
		UTexture2D* ScreenshotTexture = SaveMetadata.Screenshot.LoadSynchronous();
		UTexture2D* BrushTexture = IsValid(ScreenshotTexture) ? ScreenshotTexture : DefaultScreenshotTexture.Get();
		SaveScreenshotImage->SetBrushFromTexture(BrushTexture);
	}

	if (IsValid(PlayerNameText))
	{
		PlayerNameText->SetText(FText::FromString(SaveMetadata.CharacterName));
	}

	if (IsValid(PlayerLevelText))
	{
		PlayerLevelText->SetText(GetPlayerLevelText());
	}

	if (IsValid(PlayTimeText))
	{
		PlayTimeText->SetText(GetPlayTimeText());
	}

	if (IsValid(SaveLabelText))
	{
		SaveLabelText->SetText(GetSlotTypeText());
	}

	if (IsValid(LocationText))
	{
		LocationText->SetText(GetLocationText());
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
		return NSLOCTEXT("ProtoSave", "SaveEntryQuick", "QUICK");
	case EProtoSaveSlotType::Auto:
		return NSLOCTEXT("ProtoSave", "SaveEntryAuto", "AUTO");
	case EProtoSaveSlotType::Manual:
	default:
		return FText::Format(NSLOCTEXT("ProtoSave", "SaveEntryManual", "#{0}"), FText::AsNumber(SaveMetadata.SaveIndex + 1));
	}
}

FText UProtoSaveEntry::GetPlayerLevelText() const
{
	return FText::Format(PlayerLevelFormat, FText::AsNumber(FMath::Max(1, SaveMetadata.PlayerLevel)));
}

FText UProtoSaveEntry::GetPlayTimeText() const
{
	const int32 TotalSeconds = FMath::Max(0, FMath::RoundToInt(SaveMetadata.PlayTimeSeconds));
	const int32 Hours = TotalSeconds / 3600;
	const int32 Minutes = (TotalSeconds % 3600) / 60;
	const int32 Seconds = TotalSeconds % 60;
	return FText::FromString(FString::Printf(TEXT("%02d:%02d:%02d"), Hours, Minutes, Seconds));
}

FText UProtoSaveEntry::GetLocationText() const
{
	if (!SaveMetadata.LocationName.IsEmpty())
	{
		return SaveMetadata.LocationName;
	}

	if (SaveMetadata.MapName != NAME_None)
	{
		return FText::FromName(SaveMetadata.MapName);
	}

	return EmptyLocationText;
}
