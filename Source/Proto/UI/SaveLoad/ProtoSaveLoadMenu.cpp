// Sarillo Creative Co.

#include "UI/SaveLoad/ProtoSaveLoadMenu.h"

#include "Blueprint/WidgetTree.h"
#include "Characters/Player/Core/ProtoPlayerController.h"
#include "Components/Button.h"
#include "Components/ScrollBox.h"
#include "Components/ScrollBoxSlot.h"
#include "Components/TextBlock.h"
#include "Components/Widget.h"
#include "Kismet/GameplayStatics.h"
#include "Subsystems/ProtoSaveSubsystem.h"
#include "UI/Popups/ProtoConfirmationPopup.h"
#include "UI/SaveLoad/ProtoSaveEntry.h"

void UProtoSaveLoadMenu::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (IsValid(WidgetTree))
	{
		WidgetTree->ForEachWidget([](UWidget* Widget)
		{
			if (UButton* Button = Cast<UButton>(Widget))
			{
				Button->IsFocusable = false;
			}
		});
	}

	if (IsValid(NewSaveButton))
	{
		NewSaveButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleNewSaveButtonClicked);
	}

	if (IsValid(BackButton))
	{
		BackButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleBackButtonClicked);
	}
}

void UProtoSaveLoadMenu::NativeDestruct()
{
	if (IsValid(SaveScrollBox))
	{
		SaveScrollBox->ClearChildren();
	}

	Super::NativeDestruct();
}

void UProtoSaveLoadMenu::OpenLoadMode()
{
	SetMenuMode(EProtoSaveLoadMenuMode::Load);
}

void UProtoSaveLoadMenu::OpenSaveMode()
{
	SetMenuMode(EProtoSaveLoadMenuMode::Save);
}

void UProtoSaveLoadMenu::SetMenuMode(EProtoSaveLoadMenuMode NewMode)
{
	CurrentMode = NewMode;

	if (IsValid(SaveLoadTitleText))
	{
		SaveLoadTitleText->SetText(CurrentMode == EProtoSaveLoadMenuMode::Save ? SaveTitleText : LoadTitleText);
	}

	if (IsValid(NewSaveButton))
	{
		NewSaveButton->SetVisibility(CurrentMode == EProtoSaveLoadMenuMode::Save ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}

	RefreshSaveEntries();
}

void UProtoSaveLoadMenu::RefreshSaveEntries()
{
	if (!IsValid(SaveScrollBox))
	{
		return;
	}

	SaveScrollBox->ClearChildren();

	UGameInstance* GameInstance = GetGameInstance();
	const UProtoSaveSubsystem* SaveSubsystem = IsValid(GameInstance)
		? GameInstance->GetSubsystem<UProtoSaveSubsystem>()
		: nullptr;
	if (!IsValid(SaveSubsystem) || !SaveEntryClass)
	{
		if (IsValid(EmptySavesText))
		{
			EmptySavesText->SetText(EmptySavesMessage);
			EmptySavesText->SetVisibility(ESlateVisibility::Visible);
		}
		return;
	}

	TArray<FProtoSaveMetadata> Saves = SaveSubsystem->GetKnownSaves();
	Saves.RemoveAll([SaveSubsystem](const FProtoSaveMetadata& SaveMetadata)
	{
		return SaveMetadata.SlotName.IsEmpty() || !SaveSubsystem->DoesSaveExist(SaveMetadata.SlotName);
	});

	Saves.Sort([](const FProtoSaveMetadata& Left, const FProtoSaveMetadata& Right)
	{
		return Left.RealSaveTime > Right.RealSaveTime;
	});

	for (const FProtoSaveMetadata& SaveMetadata : Saves)
	{
		UProtoSaveEntry* SaveEntry = CreateWidget<UProtoSaveEntry>(GetOwningPlayer(), SaveEntryClass);
		if (!IsValid(SaveEntry))
		{
			continue;
		}

		SaveEntry->SetSaveMetadata(SaveMetadata);
		SaveEntry->OnSaveEntrySelected.AddUniqueDynamic(this, &ThisClass::HandleSaveEntrySelected);
		SaveEntry->OnSaveEntryRightClicked.AddUniqueDynamic(this, &ThisClass::HandleSaveEntryRightClicked);
		if (UScrollBoxSlot* SaveEntrySlot = Cast<UScrollBoxSlot>(SaveScrollBox->AddChild(SaveEntry)))
		{
			SaveEntrySlot->SetPadding(SaveEntryPadding);
		}
	}

	if (IsValid(EmptySavesText))
	{
		EmptySavesText->SetText(EmptySavesMessage);
		EmptySavesText->SetVisibility(Saves.IsEmpty() ? ESlateVisibility::Visible : ESlateVisibility::Collapsed);
	}
}

void UProtoSaveLoadMenu::HandleNewSaveButtonClicked()
{
	AProtoPlayerController* ProtoPlayerController = Cast<AProtoPlayerController>(GetOwningPlayer());
	if (IsValid(ProtoPlayerController))
	{
		ProtoPlayerController->ManualSaveGame();
	}

	RefreshSaveEntries();
}

void UProtoSaveLoadMenu::HandleBackButtonClicked()
{
	OnBackRequested.Broadcast();
}

void UProtoSaveLoadMenu::HandleSaveEntrySelected(const FProtoSaveMetadata& SaveMetadata)
{
	PendingSaveMetadata = SaveMetadata;

	if (CurrentMode == EProtoSaveLoadMenuMode::Load)
	{
		LoadSave(SaveMetadata);
		return;
	}

	ShowConfirmationPopup(OverwriteSaveMessage, GET_FUNCTION_NAME_CHECKED(ThisClass, HandleOverwriteConfirmed));
}

void UProtoSaveLoadMenu::HandleSaveEntryRightClicked(const FProtoSaveMetadata& SaveMetadata)
{
	PendingSaveMetadata = SaveMetadata;
	ShowConfirmationPopup(DeleteSaveMessage, GET_FUNCTION_NAME_CHECKED(ThisClass, HandleDeleteConfirmed));
}

void UProtoSaveLoadMenu::HandleOverwriteConfirmed()
{
	UProtoSaveSubsystem* SaveSubsystem = GetGameInstance()
		? GetGameInstance()->GetSubsystem<UProtoSaveSubsystem>()
		: nullptr;
	if (IsValid(SaveSubsystem))
	{
		SaveSubsystem->OverwriteSave(GetOwningPlayer(), PendingSaveMetadata);
	}

	RefreshSaveEntries();
}

void UProtoSaveLoadMenu::HandleDeleteConfirmed()
{
	UProtoSaveSubsystem* SaveSubsystem = GetGameInstance()
		? GetGameInstance()->GetSubsystem<UProtoSaveSubsystem>()
		: nullptr;
	if (IsValid(SaveSubsystem))
	{
		SaveSubsystem->DeleteSave(PendingSaveMetadata.SlotName);
	}

	RefreshSaveEntries();
}

void UProtoSaveLoadMenu::LoadSave(const FProtoSaveMetadata& SaveMetadata)
{
	UProtoSaveSubsystem* SaveSubsystem = GetGameInstance()
		? GetGameInstance()->GetSubsystem<UProtoSaveSubsystem>()
		: nullptr;
	if (!IsValid(SaveSubsystem) || SaveMetadata.SlotName.IsEmpty())
	{
		return;
	}

	OnLoadStarted.Broadcast();

	const FName CurrentMapName = FName(*UGameplayStatics::GetCurrentLevelName(this, true));
	if (SaveMetadata.MapName != NAME_None && SaveMetadata.MapName != CurrentMapName)
	{
		SaveSubsystem->SetPendingLoadSlot(SaveMetadata.SlotName);
		UGameplayStatics::OpenLevel(this, SaveMetadata.MapName);
		return;
	}

	SaveSubsystem->LoadSave(GetOwningPlayer(), SaveMetadata.SlotName);
}

void UProtoSaveLoadMenu::ShowConfirmationPopup(const FText& Message, FName ConfirmHandlerName)
{
	if (!ConfirmationPopupClass)
	{
		return;
	}

	UProtoConfirmationPopup* ConfirmationPopup = CreateWidget<UProtoConfirmationPopup>(GetOwningPlayer(), ConfirmationPopupClass);
	if (!IsValid(ConfirmationPopup))
	{
		return;
	}

	ConfirmationPopup->ConfigurePopup(Message, ConfirmText, CancelText);
	if (ConfirmHandlerName == GET_FUNCTION_NAME_CHECKED(ThisClass, HandleOverwriteConfirmed))
	{
		ConfirmationPopup->OnConfirmed.AddUniqueDynamic(this, &ThisClass::HandleOverwriteConfirmed);
	}
	else if (ConfirmHandlerName == GET_FUNCTION_NAME_CHECKED(ThisClass, HandleDeleteConfirmed))
	{
		ConfirmationPopup->OnConfirmed.AddUniqueDynamic(this, &ThisClass::HandleDeleteConfirmed);
	}
	ConfirmationPopup->AddToViewport(100);
}
