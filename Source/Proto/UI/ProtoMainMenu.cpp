// Sarillo Creative Co.

#include "UI/ProtoMainMenu.h"

#include "Blueprint/WidgetTree.h"
#include "Components/Button.h"
#include "Components/Widget.h"
#include "Components/WidgetSwitcher.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Subsystems/ProtoSaveSubsystem.h"
#include "UI/ProtoCharacterCreationMenu.h"
#include "UI/Popups/ProtoConfirmationPopup.h"
#include "UI/SaveLoad/ProtoSaveLoadMenu.h"
#include "UI/Settings/ProtoActionMappingMenu.h"
#include "UI/Settings/ProtoAudioSettingsMenu.h"
#include "UI/Settings/ProtoControlsSettingsMenu.h"
#include "UI/Settings/ProtoDisplaySettingsMenu.h"
#include "UI/Settings/ProtoGameplaySettingsMenu.h"

void UProtoMainMenu::NativeOnInitialized()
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

	if (IsValid(ContinueGameButton))
	{
		ContinueGameButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleContinueGameButtonClicked);
	}

	if (IsValid(NewGameButton))
	{
		NewGameButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleNewGameButtonClicked);
	}

	if (IsValid(LoadGameButton))
	{
		LoadGameButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleLoadGameButtonClicked);
	}

	if (IsValid(SettingsButton))
	{
		SettingsButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleSettingsButtonClicked);
	}

	if (IsValid(QuitButton))
	{
		QuitButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleQuitButtonClicked);
	}

	if (IsValid(BackButton))
	{
		BackButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleBackButtonClicked);
	}

	if (IsValid(GameplayButton))
	{
		GameplayButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleGameplayButtonClicked);
	}

	if (IsValid(DisplayButton))
	{
		DisplayButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleDisplayButtonClicked);
	}

	if (IsValid(AudioButton))
	{
		AudioButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleAudioButtonClicked);
	}

	if (IsValid(ControlsButton))
	{
		ControlsButton->OnClicked.AddUniqueDynamic(this, &ThisClass::HandleControlsButtonClicked);
	}

	if (IsValid(SaveLoadMenu))
	{
		SaveLoadMenu->OnBackRequested.AddUniqueDynamic(this, &ThisClass::HandleSaveLoadBackRequested);
	}

	if (IsValid(ControlsMenu))
	{
		ControlsMenu->OnActionMappingRequested.AddUniqueDynamic(this, &ThisClass::HandleActionMappingRequested);
	}
}

void UProtoMainMenu::NativeConstruct()
{
	Super::NativeConstruct();
	RefreshContinueButton();
	SetMenuState(EProtoMainMenuState::Primary);
}

void UProtoMainMenu::RefreshContinueButton()
{
	UProtoSaveSubsystem* SaveSubsystem = GetGameInstance()
		? GetGameInstance()->GetSubsystem<UProtoSaveSubsystem>()
		: nullptr;
	const bool bHasSave = IsValid(SaveSubsystem) && SaveSubsystem->HasAnySave();

	if (IsValid(ContinueGameButton))
	{
		ContinueGameButton->SetIsEnabled(bHasSave);
	}

	if (IsValid(LoadGameButton))
	{
		LoadGameButton->SetIsEnabled(true);
	}
}

void UProtoMainMenu::HandleContinueGameButtonClicked()
{
	UProtoSaveSubsystem* SaveSubsystem = GetGameInstance()
		? GetGameInstance()->GetSubsystem<UProtoSaveSubsystem>()
		: nullptr;
	if (!IsValid(SaveSubsystem) || !SaveSubsystem->GetMostRecentSaveMetadata(PendingContinueMetadata))
	{
		RefreshContinueButton();
		return;
	}

	ShowConfirmationPopup(ContinueConfirmMessage, GET_FUNCTION_NAME_CHECKED(ThisClass, HandleContinueConfirmed));
}

void UProtoMainMenu::HandleNewGameButtonClicked()
{
	UProtoSaveSubsystem* SaveSubsystem = GetGameInstance()
		? GetGameInstance()->GetSubsystem<UProtoSaveSubsystem>()
		: nullptr;
	ShowConfirmationPopup(NewGameConfirmMessage, GET_FUNCTION_NAME_CHECKED(ThisClass, HandleNewGameConfirmed));
}

void UProtoMainMenu::HandleLoadGameButtonClicked()
{
	ShowLoadMenu();
}

void UProtoMainMenu::HandleSettingsButtonClicked()
{
	SetMenuState(EProtoMainMenuState::SettingsButtons);
}

void UProtoMainMenu::HandleQuitButtonClicked()
{
	ShowConfirmationPopup(QuitConfirmMessage, GET_FUNCTION_NAME_CHECKED(ThisClass, HandleQuitConfirmed));
}

void UProtoMainMenu::HandleBackButtonClicked()
{
	if (MenuState == EProtoMainMenuState::SettingsMenu)
	{
		if (IsValid(MenuSwitcher) && IsValid(ProtoActionMappingMenu) && MenuSwitcher->GetActiveWidget() == ProtoActionMappingMenu && IsValid(ControlsMenu))
		{
			ShowSettingsMenu(ControlsMenu);
			return;
		}

		SetMenuState(EProtoMainMenuState::SettingsButtons);
		return;
	}

	SetMenuState(EProtoMainMenuState::Primary);
}

void UProtoMainMenu::HandleGameplayButtonClicked()
{
	ShowSettingsMenu(GameplayMenu);
}

void UProtoMainMenu::HandleDisplayButtonClicked()
{
	ShowSettingsMenu(DisplayMenu);
}

void UProtoMainMenu::HandleAudioButtonClicked()
{
	ShowSettingsMenu(AudioMenu);
}

void UProtoMainMenu::HandleControlsButtonClicked()
{
	ShowSettingsMenu(ControlsMenu);
}

void UProtoMainMenu::HandleActionMappingRequested()
{
	ShowActionMappingMenu();
}

void UProtoMainMenu::HandleSaveLoadBackRequested()
{
	SetMenuState(EProtoMainMenuState::Primary);
	RefreshContinueButton();
}

void UProtoMainMenu::HandleContinueConfirmed()
{
	LoadSave(PendingContinueMetadata);
}

void UProtoMainMenu::HandleNewGameConfirmed()
{
	ShowCharacterCreationMenu();
}

void UProtoMainMenu::HandleLoadGameConfirmed()
{
	ShowLoadMenu();
}

void UProtoMainMenu::HandleQuitConfirmed()
{
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}

void UProtoMainMenu::SetMenuState(EProtoMainMenuState NewMenuState)
{
	MenuState = NewMenuState;

	const bool bPrimaryEnabled = MenuState == EProtoMainMenuState::Primary;
	if (IsValid(PrimaryButtonBox))
	{
		PrimaryButtonBox->SetIsEnabled(bPrimaryEnabled);
	}

	if (IsValid(SecondaryButtonBorder))
	{
		SecondaryButtonBorder->SetVisibility(
			MenuState == EProtoMainMenuState::SettingsButtons || MenuState == EProtoMainMenuState::SettingsMenu
				? ESlateVisibility::Visible
				: ESlateVisibility::Collapsed);
	}

	if (IsValid(BackButton))
	{
		BackButton->SetVisibility(
			MenuState == EProtoMainMenuState::SettingsButtons || MenuState == EProtoMainMenuState::SettingsMenu
				? ESlateVisibility::Visible
				: ESlateVisibility::Collapsed);
	}

	if (IsValid(MenuSwitcher))
	{
		MenuSwitcher->SetVisibility(
			MenuState == EProtoMainMenuState::LoadMenu || MenuState == EProtoMainMenuState::SettingsMenu
				? ESlateVisibility::Visible
				: ESlateVisibility::Collapsed);
	}

	if (MenuState == EProtoMainMenuState::Primary)
	{
		RefreshContinueButton();
	}

	if (MenuState == EProtoMainMenuState::SettingsButtons)
	{
		RefreshSettingsButtonStates(nullptr);
	}
}

void UProtoMainMenu::ShowLoadMenu()
{
	if (IsValid(MenuSwitcher) && IsValid(SaveLoadMenu))
	{
		MenuSwitcher->SetActiveWidget(SaveLoadMenu);
		SaveLoadMenu->OpenLoadMode();
	}

	SetMenuState(EProtoMainMenuState::LoadMenu);
}

void UProtoMainMenu::ShowSettingsMenu(UWidget* SettingsMenu)
{
	if (!IsValid(SettingsMenu))
	{
		UE_LOG(LogTemp, Warning, TEXT("Main menu settings page is not assigned."));
		return;
	}

	if (IsValid(MenuSwitcher))
	{
		MenuSwitcher->SetActiveWidget(SettingsMenu);
	}

	SetMenuState(EProtoMainMenuState::SettingsMenu);
	RefreshSettingsButtonStates(SettingsMenu);
}

void UProtoMainMenu::ShowActionMappingMenu()
{
	if (!IsValid(ProtoActionMappingMenu))
	{
		UE_LOG(LogTemp, Warning, TEXT("ProtoActionMappingMenu is not assigned."));
		return;
	}

	if (IsValid(MenuSwitcher))
	{
		MenuSwitcher->SetActiveWidget(ProtoActionMappingMenu);
	}

	SetMenuState(EProtoMainMenuState::SettingsMenu);
	RefreshSettingsButtonStates(ControlsMenu);
}

void UProtoMainMenu::ShowCharacterCreationMenu()
{
	if (!CharacterCreationMenuClass)
	{
		UE_LOG(LogTemp, Warning, TEXT("CharacterCreationMenuClass is not assigned. Starting new game directly."));
		StartNewGame();
		return;
	}

	if (!IsValid(CharacterCreationMenu))
	{
		CharacterCreationMenu = CreateWidget<UProtoCharacterCreationMenu>(GetOwningPlayer(), CharacterCreationMenuClass);
		if (IsValid(CharacterCreationMenu))
		{
			CharacterCreationMenu->AddToViewport(50);
		}
	}

	if (!IsValid(CharacterCreationMenu))
	{
		return;
	}

	SetVisibility(ESlateVisibility::Collapsed);
	CharacterCreationMenu->OpenCharacterCreation(NewGameMapName);
}

void UProtoMainMenu::RefreshSettingsButtonStates(UWidget* ActiveSettingsMenu)
{
	if (IsValid(GameplayButton))
	{
		GameplayButton->SetIsEnabled(ActiveSettingsMenu != GameplayMenu);
	}
	if (IsValid(DisplayButton))
	{
		DisplayButton->SetIsEnabled(ActiveSettingsMenu != DisplayMenu);
	}
	if (IsValid(AudioButton))
	{
		AudioButton->SetIsEnabled(ActiveSettingsMenu != AudioMenu);
	}
	if (IsValid(ControlsButton))
	{
		ControlsButton->SetIsEnabled(ActiveSettingsMenu != ControlsMenu);
	}
}

void UProtoMainMenu::StartNewGame()
{
	if (NewGameMapName != NAME_None)
	{
		UGameplayStatics::OpenLevel(this, NewGameMapName);
	}
}

void UProtoMainMenu::LoadSave(const FProtoSaveMetadata& SaveMetadata)
{
	UProtoSaveSubsystem* SaveSubsystem = GetGameInstance()
		? GetGameInstance()->GetSubsystem<UProtoSaveSubsystem>()
		: nullptr;
	if (!IsValid(SaveSubsystem) || SaveMetadata.SlotName.IsEmpty())
	{
		return;
	}

	const FName CurrentMapName = FName(*UGameplayStatics::GetCurrentLevelName(this, true));
	if (SaveMetadata.MapName != NAME_None && SaveMetadata.MapName != CurrentMapName)
	{
		SaveSubsystem->SetPendingLoadSlot(SaveMetadata.SlotName);
		UGameplayStatics::OpenLevel(this, SaveMetadata.MapName);
		return;
	}

	SaveSubsystem->LoadSave(GetOwningPlayer(), SaveMetadata.SlotName);
}

void UProtoMainMenu::ShowConfirmationPopup(const FText& Message, FName ConfirmHandlerName)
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
	if (ConfirmHandlerName == GET_FUNCTION_NAME_CHECKED(ThisClass, HandleContinueConfirmed))
	{
		ConfirmationPopup->OnConfirmed.AddUniqueDynamic(this, &ThisClass::HandleContinueConfirmed);
	}
	else if (ConfirmHandlerName == GET_FUNCTION_NAME_CHECKED(ThisClass, HandleNewGameConfirmed))
	{
		ConfirmationPopup->OnConfirmed.AddUniqueDynamic(this, &ThisClass::HandleNewGameConfirmed);
	}
	else if (ConfirmHandlerName == GET_FUNCTION_NAME_CHECKED(ThisClass, HandleLoadGameConfirmed))
	{
		ConfirmationPopup->OnConfirmed.AddUniqueDynamic(this, &ThisClass::HandleLoadGameConfirmed);
	}
	else if (ConfirmHandlerName == GET_FUNCTION_NAME_CHECKED(ThisClass, HandleQuitConfirmed))
	{
		ConfirmationPopup->OnConfirmed.AddUniqueDynamic(this, &ThisClass::HandleQuitConfirmed);
	}
	ConfirmationPopup->AddToViewport(100);
}
